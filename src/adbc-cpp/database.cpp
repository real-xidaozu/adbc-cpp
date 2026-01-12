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

#include "database.hpp"
#include "status.hpp"

#include <arrow/status.h>

#include <arrow-adbc/adbc.h>

namespace adbc {

auto Database::Make(const Options& options) -> arrow::Result<DatabasePtr>
{
	struct MakeSharedEnabler : public Database {
		MakeSharedEnabler() : Database(){}
	};

    auto database = std::make_shared<MakeSharedEnabler>();
    ADBC_RETURN_NOT_OK(AdbcDatabaseNew, **database);

    for (const auto& [key, value] : options) {
        ADBC_RETURN_NOT_OK(AdbcDatabaseSetOption, **database, key.c_str(), value.c_str());
    }

    ADBC_RETURN_NOT_OK(AdbcDatabaseInit, **database);
    return database;
}

Database::Database()
  : database_{}
{
    //
}

Database::~Database()
{
    // Only release if we initialized the database.
    // If an error occurs while releasing, ignore it.
    // There's no way for us to handle this error.
    if (database_.private_data) {
        AdbcDatabaseRelease(&database_, nullptr);
    }
}

AdbcDatabase* Database::operator*()
{
    return &database_;
}

}
