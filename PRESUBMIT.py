# Copyright 2020 The Tint Authors.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import os
import platform
import subprocess

LINT_FILTERS = [
  # Rvalue ref checks are unreliable.
  '-build/c++11',
  # Need to fix header names not matching cpp names.
  '-build/include_order',
  # Too many to fix at the moment.
  '-readability/casting',
  # Need to refactor large methods to fix.
  '-readability/fn_size',
  # Lots of usage to fix first.
  '-runtime/int',
  # Lots of non-const references need to be fixed
  '-runtime/references',
  # We are not thread safe, so this will never pass.
  '-runtime/threadsafe_fn',
  # Figure out how to deal with #defines that git cl format creates.
  '-whitespace/indent',
]


def _DoCommonChecks(input_api, output_api):
    cpp_source_filter = lambda x: input_api.FilterSourceFile(
      x, white_list=(r'\.(?:c|cc|cpp|h)$',))
    
    results = []
    results.extend(input_api.canned_checks.CheckChangedLUCIConfigs(input_api, output_api))
    results.extend(input_api.canned_checks.CheckGNFormatted(input_api, output_api))
    results.extend(input_api.canned_checks.CheckChangeLintsClean(
        input_api, output_api, cpp_source_filter, LINT_FILTERS))
    return results

def CheckChangeOnUpload(input_api, output_api):
    return _DoCommonChecks(input_api, output_api)

def CheckChangeOnCommit(input_api, output_api):
    return _DoCommonChecks(input_api, output_api)
