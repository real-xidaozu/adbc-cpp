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

#include <arrow/status.h>
#include <arrow/result.h>

#include <arrow-adbc/adbc.h>

#include <memory>
#include <string>
#include <vector>

namespace arrow {

class RecordBatchReader;

}

namespace adbc {

class Database;

class Connection
{
  public:
    using ConnectionPtr = std::shared_ptr<Connection>;
    using Options = std::vector<std::pair<std::string, std::string>>;

    static auto Make(AdbcDatabase* database, const Options& options) -> arrow::Result<ConnectionPtr>;

    ~Connection();

	  AdbcConnection* operator *();

    arrow::Status Cancel();

    arrow::Status Commit();

    arrow::Status Rollback();

  private:
    Connection();

  private:
    AdbcConnection connection_;
};

}
