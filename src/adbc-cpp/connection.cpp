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

#include "connection.hpp"
#include "status.hpp"

#include <arrow-adbc/adbc.h>

namespace adbc {

auto Connection::Make(AdbcDatabase* database, const Options& options) -> arrow::Result<ConnectionPtr>
{
	struct MakeSharedEnabler : public Connection {
		MakeSharedEnabler() : Connection(){}
	};

    auto connection = std::make_shared<MakeSharedEnabler>();
    ADBC_RETURN_NOT_OK(AdbcConnectionNew, **connection);

    for (const auto& [key, value] : options) {
        ADBC_RETURN_NOT_OK(AdbcConnectionSetOption, **connection, key.c_str(), value.c_str());
    }

    ADBC_RETURN_NOT_OK(AdbcConnectionInit, **connection, database);
    return connection;
}

Connection::Connection()
    : connection_{}
{
    //
}

Connection::~Connection()
{
    // Only release if we initialized the connection.
    // If an error occurs while releasing, ignore it.
    // There's no way for us to handle this error.
    if (connection_.private_data) {
        AdbcConnectionRelease(&connection_, nullptr);
    }
}

AdbcConnection* Connection::operator*()
{
    return &connection_;
}

arrow::Status Connection::Cancel()
{
    ADBC_RETURN_NOT_OK(AdbcConnectionCancel, &connection_);
    return arrow::Status::OK();
}

arrow::Status Connection::Commit()
{
    ADBC_RETURN_NOT_OK(AdbcConnectionCommit, &connection_);
    return arrow::Status::OK();
}

arrow::Status Connection::Rollback()
{
    ADBC_RETURN_NOT_OK(AdbcConnectionRollback, &connection_);
    return arrow::Status::OK();
}

}
