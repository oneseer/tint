package main

func getDiffStringSlices(a, b []string) (diff, same []string) {
	mb := make(map[string]struct{}, len(b))
	for _, x := range b {
		mb[x] = struct{}{}
	}
	for _, x := range a {
		if _, found := mb[x]; !found {
			diff = append(diff, x)
		} else {
			same = append(same, x)
		}
	}
	return diff, same
}
