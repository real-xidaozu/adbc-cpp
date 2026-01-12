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

#include "statement.hpp"
#include "status.hpp"
#include "data.hpp"

#include <arrow/record_batch.h>
#include <arrow/c/bridge.h>

#include <arrow-adbc/adbc.h>


namespace adbc {

///////////////////////////////////////////////////////////////////////////////
// Statement
///////////////////////////////////////////////////////////////////////////////

Statement::Statement()
    : statement_{}
{
    //
}

Statement::~Statement()
{
    //
}

auto Statement::operator*() -> AdbcStatement*
{
    return &statement_;
}

auto Statement::Cancel() -> arrow::Status
{
    ADBC_RETURN_NOT_OK(AdbcStatementCancel, **this);
    return arrow::Status::OK();
}

///////////////////////////////////////////////////////////////////////////////
// PreparedStatement
///////////////////////////////////////////////////////////////////////////////

auto PreparedStatement::Make(AdbcConnection* connection, const std::string& query,
    const Options& options) -> arrow::Result<PreparedStatementPtr>
{
	struct MakeSharedEnabler : public PreparedStatement {
		MakeSharedEnabler() : PreparedStatement(){}
	};

    auto statement = std::make_shared<MakeSharedEnabler>();
    ADBC_RETURN_NOT_OK(AdbcStatementNew, connection, **statement);

    for (const auto& [key, value] : options) {
        ADBC_RETURN_NOT_OK(AdbcStatementSetOption, **statement, key.c_str(), value.c_str());
    }

    ADBC_RETURN_NOT_OK(AdbcStatementSetSqlQuery, **statement, query.c_str());

    return statement;
}

PreparedStatement::PreparedStatement()
{
    //
}

auto PreparedStatement::Execute(int64_t* rows_affected/* = nullptr*/) -> arrow::Result<RecordBatchReaderPtr>
{
    return Execute(nullptr, rows_affected);
}

auto PreparedStatement::Execute(const RecordBatchPtr& input,
    int64_t* rows_affected/* = nullptr*/) -> arrow::Result<RecordBatchReaderPtr>
{
    if (input != nullptr && input->num_rows() > 0) {
        ADBC_RETURN_NOT_OK(AdbcStatementPrepare, **this);

        const auto input_array = adbc::make_data<ArrowArray>();
        ARROW_RETURN_NOT_OK(arrow::ExportRecordBatch(*input, input_array.get()));

        const auto input_schema = adbc::make_data<ArrowSchema>();
        ARROW_RETURN_NOT_OK(arrow::ExportSchema(*input->schema(), input_schema.get()));

        ADBC_RETURN_NOT_OK(AdbcStatementBind, **this, input_array.get(), input_schema.get());
    }

    const auto result = adbc::make_data<ArrowArrayStream>();
    ADBC_RETURN_NOT_OK(AdbcStatementExecuteQuery, **this, result.get(), rows_affected);

    return arrow::ImportRecordBatchReader(result.get());
}

///////////////////////////////////////////////////////////////////////////////
// IngestStatement
///////////////////////////////////////////////////////////////////////////////

auto IngestStatement::Make(AdbcConnection* connection, IngestMode mode,
    const std::string& table, const std::string& schema/*= ""*/,
    const std::string& catalog/*= ""*/, const Options& options) -> arrow::Result<IngestStatementPtr>
{
	struct MakeSharedEnabler : public IngestStatement {
		MakeSharedEnabler() : IngestStatement(){}
	};

    auto statement = std::make_shared<MakeSharedEnabler>();
    ADBC_RETURN_NOT_OK(AdbcStatementNew, connection, **statement);

    for (const auto& [key, value] : options) {
        if (key == ADBC_INGEST_OPTION_TARGET_TABLE) {
            return arrow::Status::Invalid("Target table must be passed via the 'table' argument");
        }
        else if (key == ADBC_INGEST_OPTION_TARGET_DB_SCHEMA) {
            return arrow::Status::Invalid("Target schema must be passed via the 'schema' argument");
        }
        else if (key == ADBC_INGEST_OPTION_TARGET_CATALOG) {
            return arrow::Status::Invalid("Target catalog must be passed via the 'catalog' argument");
        }
        else if (key == ADBC_INGEST_OPTION_MODE) {
            return arrow::Status::Invalid("Ingest mode must be passed via the 'mode' argument");
        }

        ADBC_RETURN_NOT_OK(AdbcStatementSetOption, **statement, key.c_str(), value.c_str());
    }

    switch (mode) {
        case IngestMode::Create:
            ADBC_RETURN_NOT_OK(AdbcStatementSetOption, **statement, ADBC_INGEST_OPTION_MODE, ADBC_INGEST_OPTION_MODE_CREATE);
            break;
        
        case IngestMode::Append:
            ADBC_RETURN_NOT_OK(AdbcStatementSetOption, **statement, ADBC_INGEST_OPTION_MODE, ADBC_INGEST_OPTION_MODE_APPEND);
            break;

        case IngestMode::CreateAppend:
            ADBC_RETURN_NOT_OK(AdbcStatementSetOption, **statement, ADBC_INGEST_OPTION_MODE, ADBC_INGEST_OPTION_MODE_CREATE_APPEND);
            break;

        case IngestMode::Replace:
            ADBC_RETURN_NOT_OK(AdbcStatementSetOption, **statement, ADBC_INGEST_OPTION_MODE, ADBC_INGEST_OPTION_MODE_REPLACE);
            break;
    }

    if (!table.empty()) {
        ADBC_RETURN_NOT_OK(AdbcStatementSetOption, **statement, ADBC_INGEST_OPTION_TARGET_TABLE, table.c_str());
    }
    else {
        return arrow::Status::Invalid("Table cannot be empty for IngestStatement");
    }

    if (!schema.empty()) {
        ADBC_RETURN_NOT_OK(AdbcStatementSetOption, **statement, ADBC_INGEST_OPTION_TARGET_DB_SCHEMA, schema.c_str());
    }

    if (!catalog.empty()) {
        ADBC_RETURN_NOT_OK(AdbcStatementSetOption, **statement, ADBC_INGEST_OPTION_TARGET_CATALOG, catalog.c_str());
    }

    return statement;
}

IngestStatement::IngestStatement()
{
    //
}

auto IngestStatement::Execute(const RecordBatchPtr& input) -> arrow::Result<int64_t>
{
    if (input == nullptr || input->num_rows() == 0) {
        return 0;
    }

    const auto input_array = adbc::make_data<ArrowArray>();
    ARROW_RETURN_NOT_OK(arrow::ExportRecordBatch(*input, input_array.get()));

    const auto input_schema = adbc::make_data<ArrowSchema>();
    ARROW_RETURN_NOT_OK(arrow::ExportSchema(*input->schema(), input_schema.get()));

    int64_t rows_affected = -1;
    ADBC_RETURN_NOT_OK(AdbcStatementBind, **this, input_array.get(), input_schema.get());
    ADBC_RETURN_NOT_OK(AdbcStatementExecuteQuery, **this, nullptr, &rows_affected);

    return rows_affected;
}

}
