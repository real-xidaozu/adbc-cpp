// Copyright 2026 Xidaozu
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

#pragma once

#include <arrow/result.h>
#include <arrow/status.h>

#include <arrow-adbc/adbc.h>

#include <memory>
#include <string>
#include <vector>

namespace adbc {

class Database
{
  public:
    using DatabasePtr = std::shared_ptr<Database>;
    using Options = std::vector<std::pair<std::string, std::string>>;

    static auto Make(const Options& options) -> arrow::Result<DatabasePtr>;

    ~Database();

	AdbcDatabase* operator *();

  private:
    Database();

  private:
    AdbcDatabase database_;
};

}
