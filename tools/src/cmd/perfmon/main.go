// Copyright 2022 The Tint Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

package main

import (
	"context"
	"crypto/sha256"
	"encoding/hex"
	"encoding/json"
	"errors"
	"flag"
	"fmt"
	"io"
	"log"
	"os"
	"os/exec"
	"path/filepath"
	"reflect"
	"sort"
	"strings"
	"time"

	"dawn.googlesource.com/tint/tools/src/bench"
	"github.com/go-git/go-git/v5"
	"github.com/go-git/go-git/v5/config"
	"github.com/go-git/go-git/v5/plumbing"
	"github.com/go-git/go-git/v5/plumbing/object"
	"github.com/go-git/go-git/v5/plumbing/transport"
	"github.com/go-git/go-git/v5/plumbing/transport/http"
	"github.com/shirou/gopsutil/cpu"
)

// main entry point
func main() {
	var cfgPath string
	flag.StringVar(&cfgPath, "c", "config.json", "the config file")
	flag.Parse()

	if err := run(cfgPath); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}

// run starts the perfmon tool with the given config path
func run(cfgPath string) error {
	if err := findTools(); err != nil {
		return err
	}

	cfg, err := loadConfig(cfgPath)
	if err != nil {
		return err
	}

	tintDir, resultsDir, err := makeWorkingDirs(cfg)
	if err != nil {
		return err
	}
	tintRepo, tintWorktree, err := createOrOpenGitRepo(tintDir, cfg.Tint)
	if err != nil {
		return err
	}
	resultsRepo, resultsWorktree, err := createOrOpenGitRepo(resultsDir, cfg.Results)
	if err != nil {
		return err
	}

	sysInfo, err := cpu.Info()
	if err != nil {
		return fmt.Errorf("failed to obtain system info:\n  %v", err)
	}

	e := env{
		cfg:             cfg,
		system:          sysInfo,
		systemID:        hash(sysInfo)[:8],
		tintDir:         tintDir,
		buildDir:        filepath.Join(tintDir, "out"),
		resultsDir:      resultsDir,
		tintRepo:        tintRepo,
		tintWorktree:    tintWorktree,
		resultsRepo:     resultsRepo,
		resultsWorktree: resultsWorktree,
	}

	for true {
		log.Println("calculating list of changes to benchmark...")
		changesToBenchmark, err := e.changesToBenchmark()
		if err != nil {
			return err
		}

		if len(changesToBenchmark) == 0 {
			log.Println("nothing to do. Sleeping...")
			time.Sleep(time.Minute)
			continue
		}

		log.Printf("benchmarking %v changes...\n", len(changesToBenchmark))
		for i, c := range changesToBenchmark {
			log.Printf("benchmarking %v/%v....\n", i+1, len(changesToBenchmark))

			log.Printf("checking out tint at '%v'...\n", c)
			if err := checkout(c, tintWorktree, cfg.Tint); err != nil {
				return err
			}
			log.Printf("benchmarking tint at '%v'...\n", c)
			res, err := e.fetchDepsBuildAndBenchmarkTint()
			if err != nil {
				return err
			}
			log.Printf("pushing results...\n")
			if err := e.pushUpdatedResults(*res); err != nil {
				return err
			}
		}

	}

	return nil
}

// Config holds the root configuration options for the perfmon tool
type Config struct {
	WorkingDir           string
	RootChange           plumbing.Hash
	Tint                 GitConfig
	Results              GitConfig
	Timeouts             TimeoutsConfig
	BenchmarkRepetitions int
}

// GitConfig holds the configuration options for accessing a git repo
type GitConfig struct {
	URL    string
	Branch string
	Auth   AuthConfig
}

// TimeoutsConfig holds the configuration options for timeouts
type TimeoutsConfig struct {
	Sync      time.Duration
	Build     time.Duration
	Benchmark time.Duration
}

// HistoricResults contains the full set of historic benchmark results for a
// given system
type HistoricResults struct {
	System  []cpu.InfoStat
	Commits []CommitResults
}

// CommitResults holds the results of a single tint commit
type CommitResults struct {
	Commit            string
	CommitTime        time.Time
	CommitDescription string
	Benchmarks        []Benchmark
}

// Benchmark holds the benchmark results for a single test
type Benchmark struct {
	Name   string
	Mean   float64
	Median float64
	Stddev float64
}

// setDefaults assigns default values to unassigned fields of cfg
func (cfg *Config) setDefaults() {
	if cfg.RootChange.IsZero() {
		cfg.RootChange = plumbing.NewHash("be2362b18c792364c6bf5744db6d3837fbc655a0")
	}
	cfg.Tint.setDefaults()
	cfg.Results.setDefaults()
	cfg.Timeouts.setDefaults()
	if cfg.BenchmarkRepetitions == 0 {
		cfg.BenchmarkRepetitions = 5
	}
}

// setDefaults assigns default values to unassigned fields of cfg
func (cfg *GitConfig) setDefaults() {
	if cfg.Branch == "" {
		cfg.Branch = "main"
	}
}

// setDefaults assigns default values to unassigned fields of cfg
func (cfg *TimeoutsConfig) setDefaults() {
	if cfg.Sync == 0 {
		cfg.Sync = time.Minute * 10
	}
	if cfg.Build == 0 {
		cfg.Build = time.Minute * 10
	}
	if cfg.Benchmark == 0 {
		cfg.Benchmark = time.Minute * 30
	}
}

// AuthConfig holds the authentication options for accessing a git repo
type AuthConfig struct {
	Username string
	Password string
}

// authMethod returns a http.BasicAuth contructed from the AuthConfig
func (cfg AuthConfig) authMethod() transport.AuthMethod {
	if cfg.Username != "" || cfg.Password != "" {
		return &http.BasicAuth{Username: cfg.Username, Password: cfg.Password}
	}
	return nil
}

// env holds the perfmon main enviroment state
type env struct {
	cfg             Config
	system          []cpu.InfoStat
	systemID        string
	tintDir         string
	buildDir        string
	resultsDir      string
	tintRepo        *git.Repository
	tintWorktree    *git.Worktree
	resultsRepo     *git.Repository
	resultsWorktree *git.Worktree
}

// changesToBenchmark fetches the list of changes that do not currently have
// benchmark results, which should be benchmarked.
func (e env) changesToBenchmark() ([]plumbing.Hash, error) {
	log.Println("syncing tint repo...")
	if err := fetchBranch(e.tintRepo, e.cfg.Tint); err != nil {
		return nil, err
	}
	tintLatest, err := e.tintRepo.Reference(plumbing.NewRemoteReferenceName("origin", e.cfg.Tint.Branch), true)
	if err != nil {
		return nil, fmt.Errorf("failed to obtain tint latest change:\n  %w", err)
	}
	iter, err := e.tintRepo.Log(&git.LogOptions{From: tintLatest.Hash()})
	if err != nil {
		return nil, fmt.Errorf("failed to obtain tint log:\n  %w", err)
	}
	allChanges := []plumbing.Hash{}
	if err := iter.ForEach(func(c *object.Commit) error {
		allChanges = append(allChanges, c.Hash)
		return nil
	}); err != nil {
		return nil, err
	}
	changesWithBenchmarks, err := e.changesWithBenchmarks()
	if err != nil {
		return nil, fmt.Errorf("failed to gather changes with existing benchmarks:\n  %w", err)
	}
	changesToBenchmark := make([]plumbing.Hash, 0, len(allChanges))
	for _, c := range allChanges {
		if _, exists := changesWithBenchmarks[c]; !exists {
			changesToBenchmark = append(changesToBenchmark, c)
		}
		if c == e.cfg.RootChange {
			break
		}
	}
	// Reverse the order of changesToBenchmark, so that the oldest comes first.
	for i := len(changesToBenchmark)/2 - 1; i >= 0; i-- {
		j := len(changesToBenchmark) - 1 - i
		changesToBenchmark[i], changesToBenchmark[j] = changesToBenchmark[j], changesToBenchmark[i]
	}

	return changesToBenchmark, nil
}

// fetchDepsBuildAndBenchmarkTint fetches the tint third party dependencies,
// builds tint, then runs the benchmarks, returning the results.
func (e env) fetchDepsBuildAndBenchmarkTint() (*CommitResults, error) {
	head, err := e.tintRepo.Head()
	if err != nil {
		return nil, fmt.Errorf("failed to get HEAD of tint repo:\n  %w", err)
	}
	headCommit, err := e.tintRepo.CommitObject(head.Hash())
	if err != nil {
		return nil, fmt.Errorf("failed to get HEAD commit object of tint repo:\n  %w", err)
	}
	log.Println("fetching tint dependencies...")
	if err := e.fetchTintDeps(); err != nil {
		return nil, err
	}
	log.Println("building tint...")
	if err := e.buildTint(); err != nil {
		return nil, err
	}
	log.Println("benchmarking tint...")
	benchmarks, err := e.benchmarkTint()
	if err != nil {
		return nil, err
	}
	results := &CommitResults{
		Commit:            head.Hash().String(),
		CommitDescription: strings.Split(headCommit.Message, "\n")[0],
		CommitTime:        headCommit.Committer.When,
		Benchmarks:        benchmarks,
	}
	return results, nil
}

// changesWithBenchmarks returns a set of tint changes that we already have
// benchmarks for.
func (e env) changesWithBenchmarks() (map[plumbing.Hash]struct{}, error) {
	log.Println("syncing results repo...")
	if err := fetchAndCheckoutLatest(e.resultsRepo, e.resultsWorktree, e.cfg.Results); err != nil {
		return nil, err
	}

	_, absPath, err := e.resultsFilePaths()
	if err != nil {
		return nil, err
	}

	results, err := e.loadHistoricResults(absPath)
	if err != nil {
		log.Println(fmt.Errorf("WARNING: failed to open result file '%v':\n  %w", absPath, err))
		return nil, nil
	}

	m := make(map[plumbing.Hash]struct{}, len(results.Commits))
	for _, c := range results.Commits {
		m[plumbing.NewHash(c.Commit)] = struct{}{}
	}
	return m, nil
}

func (e env) pushUpdatedResults(res CommitResults) error {
	log.Println("syncing results repo...")
	if err := fetchAndCheckoutLatest(e.resultsRepo, e.resultsWorktree, e.cfg.Results); err != nil {
		return err
	}

	relPath, absPath, err := e.resultsFilePaths()
	if err != nil {
		return err
	}

	h, err := e.loadHistoricResults(absPath)
	if err != nil {
		log.Println(fmt.Errorf("failed to open result file '%v'. Creating new file\n  %w", absPath, err))
		h = &HistoricResults{System: e.system}
	}

	h.Commits = append(h.Commits, res)

	// Sort the commits by timestamp
	sort.Slice(h.Commits, func(i, j int) bool { return h.Commits[i].CommitTime.Before(h.Commits[j].CommitTime) })

	// Write the new results to the file
	f, err := os.Create(absPath)
	if err != nil {
		return fmt.Errorf("failed to create updated results file '%v':\n  %w", absPath, err)
	}
	defer f.Close()

	if err := json.NewEncoder(f).Encode(h); err != nil {
		return fmt.Errorf("failed to encode updated results file '%v':\n  %w", absPath, err)
	}

	// Stage the file
	if _, err := e.resultsWorktree.Add(relPath); err != nil {
		return fmt.Errorf("failed to stage updated results file '%v':\n  %w", relPath, err)
	}

	// Commit the change
	msg := fmt.Sprintf("Add benchmark results for '%v'", res.Commit[:6])
	who := object.Signature{
		Name:  "tint perfmon bot",
		Email: "tint-perfmon-bot@gmail.com",
		When:  time.Now(),
	}
	hash, err := e.resultsWorktree.Commit(msg, &git.CommitOptions{Author: &who, Committer: &who})
	if err != nil {
		return fmt.Errorf("failed to commit updated results file '%v':\n  %w", absPath, err)
	}

	// Push the change
	log.Println("pushing updated results to results repo...")
	if err := e.resultsRepo.Push(&git.PushOptions{
		RemoteName: "origin",
		RefSpecs: []config.RefSpec{
			config.RefSpec(fmt.Sprintf("%v:refs/heads/%v", hash, e.cfg.Results.Branch)),
		},
		Auth: e.cfg.Results.Auth.authMethod(),
	}); err != nil {
		return fmt.Errorf("failed to push updated results file '%v':\n  %w", absPath, err)
	}

	return nil
}

// resultsFilePaths returns the paths to the results.json file, holding the
// benchmarks for the given system.
func (e env) resultsFilePaths() (relPath string, absPath string, err error) {
	dir := filepath.Join(e.resultsDir, "results")
	if err = os.MkdirAll(dir, 0777); err != nil {
		err = fmt.Errorf("failed to create results directory '%v':\n  %w", dir, err)
		return
	}
	relPath = filepath.Join("results", e.systemID+".json")
	absPath = filepath.Join(dir, e.systemID+".json")
	return
}

// loadHistoricResults loads and returns the results.json file for the given
// system.
func (e env) loadHistoricResults(path string) (*HistoricResults, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, fmt.Errorf("failed to open result file '%v':\n  %w", path, err)
	}
	defer file.Close()
	res := &HistoricResults{}
	if err := json.NewDecoder(file).Decode(res); err != nil {
		return nil, fmt.Errorf("failed to parse result file '%v':\n  %w", path, err)
	}

	if !reflect.DeepEqual(res.System, e.system) {
		log.Printf(`WARNING: results file '%v' has different system information!
File: %+v
System: %+v
`, path, res.System, e.system)
	}

	return res, nil
}

// fetchTintDeps fetches the third party tint dependencies using gclient.
func (e env) fetchTintDeps() error {
	gclientConfig := filepath.Join(e.tintDir, ".gclient")
	if _, err := os.Stat(gclientConfig); errors.Is(err, os.ErrNotExist) {
		standalone := filepath.Join(e.tintDir, "standalone.gclient")
		if err := copyFile(gclientConfig, standalone); err != nil {
			return fmt.Errorf("failed to copy '%v' to '%v':\n  %w", standalone, gclientConfig, err)
		}
	}
	if _, err := call(tools.gclient, e.tintDir, e.cfg.Timeouts.Sync,
		"sync",
		"--force",
	); err != nil {
		return fmt.Errorf("failed to fetch tint dependencies:\n  %w", err)
	}
	return nil
}

// buildTint builds the tint benchmarks.
func (e env) buildTint() error {
	if err := os.MkdirAll(e.buildDir, 0777); err != nil {
		return fmt.Errorf("failed to create build directory at '%v':\n  %w", e.buildDir, err)
	}
	if _, err := call(tools.cmake, e.buildDir, e.cfg.Timeouts.Build,
		e.tintDir,
		"-GNinja",
		"-DCMAKE_CXX_COMPILER_LAUNCHER=ccache",
		"-DCMAKE_BUILD_TYPE=Release",
		"-DTINT_BUILD_SPV_READER=1",
		"-DTINT_BUILD_WGSL_READER=1",
		"-DTINT_BUILD_GLSL_WRITER=1",
		"-DTINT_BUILD_HLSL_WRITER=1",
		"-DTINT_BUILD_MSL_WRITER=1",
		"-DTINT_BUILD_SPV_WRITER=1",
		"-DTINT_BUILD_WGSL_WRITER=1",
		"-DTINT_BUILD_BENCHMARKS=1",
	); err != nil {
		return fmt.Errorf("failed to generate tint build config:\n  %w", err)
	}
	if _, err := call(tools.ninja, e.buildDir, e.cfg.Timeouts.Build); err != nil {
		return fmt.Errorf("failed to build tint:\n  %w", err)
	}
	return nil
}

// benchmarkTint runs the tint benchmarks, returning the results.
func (e env) benchmarkTint() ([]Benchmark, error) {
	exe := filepath.Join(e.buildDir, "tint-benchmark")
	out, err := call(exe, e.buildDir, e.cfg.Timeouts.Benchmark,
		"--benchmark_format=json",
		fmt.Sprintf("--benchmark_repetitions=%v", e.cfg.BenchmarkRepetitions),
	)
	if err != nil {
		return nil, fmt.Errorf("failed to benchmark tint:\n  %w", err)
	}

	results, err := bench.Parse(out)
	if err != nil {
		return nil, fmt.Errorf("failed to parse benchmark results:\n  %w", err)
	}

	m := map[string]Benchmark{}
	for _, b := range results.Benchmarks {
		benchmark := m[b.Name]
		benchmark.Name = b.Name
		switch b.AggregateType {
		case bench.Mean:
			benchmark.Mean = float64(b.Duration) / float64(time.Second)
		case bench.Median:
			benchmark.Median = float64(b.Duration) / float64(time.Second)
		case bench.Stddev:
			benchmark.Stddev = float64(b.Duration) / float64(time.Second)
		}
		m[b.Name] = benchmark
	}

	sorted := make([]Benchmark, 0, len(m))
	for _, b := range m {
		sorted = append(sorted, b)
	}
	sort.Slice(sorted, func(i, j int) bool { return sorted[i].Name < sorted[i].Name })

	return sorted, nil
}

// loadConfig loads the perfmon config file.
func loadConfig(path string) (Config, error) {
	f, err := os.Open(path)
	if err != nil {
		return Config{}, fmt.Errorf("failed to open config file at '%v':\n  %w", path, err)
	}
	cfg := Config{}
	if err := json.NewDecoder(f).Decode(&cfg); err != nil {
		return Config{}, fmt.Errorf("failed to load config file at '%v':\n  %w", path, err)
	}
	cfg.setDefaults()
	return cfg, nil
}

// makeWorkingDirs builds the tint repo and results repo directories.
func makeWorkingDirs(cfg Config) (tintDir, resultsDir string, err error) {
	wd, err := expandHomeDir(cfg.WorkingDir)
	if err != nil {
		return "", "", err
	}
	if err := os.MkdirAll(wd, 0777); err != nil {
		return "", "", fmt.Errorf("failed to create working directory '%v':\n  %w", wd, err)
	}
	tintDir = filepath.Join(wd, "tint")
	if err := os.MkdirAll(tintDir, 0777); err != nil {
		return "", "", fmt.Errorf("failed to create working tint directory '%v':\n  %w", tintDir, err)
	}
	resultsDir = filepath.Join(wd, "results")
	if err := os.MkdirAll(resultsDir, 0777); err != nil {
		return "", "", fmt.Errorf("failed to create working results directory '%v':\n  %w", resultsDir, err)
	}
	return tintDir, resultsDir, nil
}

// createOrOpenGitRepo creates a new local repo by cloning cfg.URL into
// filepath, or opens the existing repo at filepath.
func createOrOpenGitRepo(filepath string, cfg GitConfig) (*git.Repository, *git.Worktree, error) {
	repo, err := git.PlainOpen(filepath)
	if errors.Is(err, git.ErrRepositoryNotExists) {
		log.Printf("cloning '%v' branch '%v' to '%v'...", cfg.URL, cfg.Branch, filepath)
		repo, err = git.PlainClone(filepath, false /* isBare */, &git.CloneOptions{
			URL:           cfg.URL,
			Auth:          cfg.Auth.authMethod(),
			ReferenceName: plumbing.NewBranchReferenceName(cfg.Branch),
			SingleBranch:  true,
		})
	}
	if err != nil {
		return nil, nil, fmt.Errorf("failed to open git repository '%v':\n  %w", filepath, err)
	}
	worktree, err := repo.Worktree()
	if err != nil {
		fmt.Errorf("failed to get worktree for '%v':\n  %w", cfg.URL, err)
	}
	return repo, worktree, err
}

// fetchBranch fetches the latest git changes to cfg.Branch from the remote
// server.
// Note: This does not alter HEAD.
func fetchBranch(repo *git.Repository, cfg GitConfig) error {
	log.Printf("fetching latest changes from '%v'...", cfg.URL)
	if err := repo.Fetch(&git.FetchOptions{
		RefSpecs: []config.RefSpec{
			config.RefSpec(fmt.Sprintf("+refs/heads/%[1]v:refs/remotes/origin/%[1]v", cfg.Branch)),
		},
		Auth: cfg.Auth.authMethod(),
	}); err != nil && err != git.NoErrAlreadyUpToDate {
		return fmt.Errorf("failed to fetch latest from '%v':\n  %w", cfg.URL, err)
	}
	return nil
}

// checkoutLatest checks out the latest fetched change of cfg.Branch.
// Note: call fetchBranch() to ensure that this is the latest change on the
// branch.
func checkoutLatest(worktree *git.Worktree, cfg GitConfig) error {
	if err := worktree.Checkout(&git.CheckoutOptions{
		Branch: plumbing.NewRemoteReferenceName("origin", cfg.Branch),
	}); err != nil {
		return fmt.Errorf("failed to checkout latest from '%v':\n  %w", cfg.URL, err)
	}
	return nil
}

// fetchAndCheckoutLatest calls fetchBranch() followed by checkoutLatest().
func fetchAndCheckoutLatest(repo *git.Repository, worktree *git.Worktree, cfg GitConfig) error {
	if err := fetchBranch(repo, cfg); err != nil {
		return err
	}
	if err := checkoutLatest(worktree, cfg); err != nil {
		return err
	}
	return nil
}

// checkout checks out the change with the given hash.
func checkout(hash plumbing.Hash, worktree *git.Worktree, cfg GitConfig) error {
	if err := worktree.Checkout(&git.CheckoutOptions{
		Hash: hash,
	}); err != nil {
		return fmt.Errorf("failed to checkout '%v' from '%v':\n  %w", hash, cfg.URL, err)
	}
	return nil
}

// expandHomeDir returns path with all occurances of '~' replaced with the user
// home directory.
func expandHomeDir(path string) (string, error) {
	if strings.ContainsRune(path, '~') {
		home, err := os.UserHomeDir()
		if err != nil {
			return "", fmt.Errorf("failed to expand home dir:\n  %w", err)
		}
		path = strings.ReplaceAll(path, "~", home)
	}
	return path, nil
}

// tools holds the file paths to the executables used by this tool
var tools struct {
	ccache  string
	cmake   string
	gclient string
	ninja   string
}

// findTools looks for the file paths for executables used by this tool,
// returning an error if any could not be found.
func findTools() error {
	for _, tool := range []struct {
		name string
		path *string
	}{
		{"ccache", &tools.ccache},
		{"cmake", &tools.cmake},
		{"gclient", &tools.gclient},
		{"ninja", &tools.ninja},
	} {
		path, err := exec.LookPath(tool.name)
		if err != nil {
			return fmt.Errorf("failed to find path to '%v':\n  %w", tool.name, err)
		}
		*tool.path = path
	}
	return nil
}

// copyFile copies the file at srcPath to dstPath.
func copyFile(dstPath, srcPath string) error {
	src, err := os.Open(srcPath)
	if err != nil {
		return fmt.Errorf("failed to open file '%v':\n  %w", srcPath, err)
	}
	defer src.Close()
	dst, err := os.Create(dstPath)
	if err != nil {
		return fmt.Errorf("failed to create file '%v':\n  %w", dstPath, err)
	}
	defer dst.Close()
	_, err = io.Copy(dst, src)
	return err
}

// call invokes the executable exe in the current working directory wd, with
// the provided arguments.
// If the executable does not complete within the timeout duration, then an
// error is returned.
func call(exe, wd string, timeout time.Duration, args ...string) (string, error) {
	ctx, cancel := context.WithTimeout(context.Background(), timeout)
	defer cancel()
	cmd := exec.CommandContext(ctx, exe, args...)
	cmd.Dir = wd
	out, err := cmd.CombinedOutput()
	if err != nil {
		return string(out), fmt.Errorf("'%v %v' failed:\n  %w\n%v", exe, args, err, string(out))
	}
	return string(out), nil
}

// hash returns a hash of the string representation of 'o'.
func hash(o interface{}) string {
	str := fmt.Sprintf("%+v", o)
	hash := sha256.New()
	hash.Write([]byte(str))
	return hex.EncodeToString(hash.Sum(nil))[:8]
}
