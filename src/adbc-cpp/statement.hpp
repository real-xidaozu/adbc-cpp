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

#include <arrow-adbc/adbc.h>

#include <arrow/result.h>
#include <arrow/status.h>

#include <memory>
#include <string>
#include <vector>

namespace arrow {

class RecordBatch;
class RecordBatchReader;

}

namespace adbc {

enum IngestMode : uint8_t {
    Create = 1,
    Append = 2,
    CreateAppend = 3,
    Replace = 4,
};

class PreparedStatement;
class IngestStatement;

class Statement
{
  public:
    using RecordBatchPtr = std::shared_ptr<arrow::RecordBatch>;
    using RecordBatchReaderPtr = std::shared_ptr<arrow::RecordBatchReader>;
    using Options = std::vector<std::pair<std::string, std::string>>;

    virtual ~Statement();

	  auto operator *() -> AdbcStatement*;

    auto Cancel() -> arrow::Status;

  private:
    Statement();

  private:
    friend class PreparedStatement;
    friend class IngestStatement;

    AdbcStatement statement_;
};

class PreparedStatement : public Statement
{
  public:
    using PreparedStatementPtr = std::shared_ptr<PreparedStatement>;

    static auto Make(AdbcConnection* connection, const std::string& query,
      const Options& options = {}) -> arrow::Result<PreparedStatementPtr>;

    auto Execute(int64_t* rows_affected = nullptr) -> arrow::Result<RecordBatchReaderPtr>;

    auto Execute(const RecordBatchPtr& input, int64_t* rows_affected = nullptr) -> arrow::Result<RecordBatchReaderPtr>;

  private:
    PreparedStatement();
};

class IngestStatement : public Statement
{
  public:
    using IngestStatementPtr = std::shared_ptr<IngestStatement>;

    static auto Make(AdbcConnection* connection, IngestMode mode,
        const std::string& table, const std::string& schema = "",
        const std::string& catalog = "", const Options& options = {}) -> arrow::Result<IngestStatementPtr>;
    
    auto Execute(const RecordBatchPtr& input) -> arrow::Result<int64_t>;
  
  private:
    IngestStatement();
};

}
