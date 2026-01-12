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

namespace arrow {

inline arrow::Status ToStatus(AdbcStatusCode code, AdbcError error)
{
    const char* message = error.message ? error.message : "";

    switch(code) {
        // No error.
        case ADBC_STATUS_OK:               
            return arrow::Status::OK();

        // An unknown error occurred.
        case ADBC_STATUS_UNKNOWN:          
            return arrow::Status::NotImplemented("[Unknown Error] - ", message, " (", error.vendor_code, ")");

        // The operation is not implemented or supported.
        case ADBC_STATUS_NOT_IMPLEMENTED:  
            return arrow::Status::NotImplemented("[Not Implemented] - ", message, " (", error.vendor_code, ")");

        // A requested resource was not found.
        case ADBC_STATUS_NOT_FOUND:        
            return arrow::Status::KeyError("[Not Found] ", message, " (", error.vendor_code, ")");

        // A requested resource already exists.
        case ADBC_STATUS_ALREADY_EXISTS:   
            return arrow::Status::AlreadyExists("[Already Exists] ", message, " (", error.vendor_code, ")");

        // The arguments are invalid, likely a programming error.
        case ADBC_STATUS_INVALID_ARGUMENT: 
            return arrow::Status::Invalid("[Invalid Argument] ", message, " (", error.vendor_code, ")");

        // The preconditions for the operation are not met, likely a programming error.
        case ADBC_STATUS_INVALID_STATE:    
            return arrow::Status::Invalid("[Invalid State] ", message, " (", error.vendor_code, ")");

        // Invalid data was processed (not a programming error).
        case ADBC_STATUS_INVALID_DATA:     
            return arrow::Status::Invalid("[Invalid Data] ", message, " (", error.vendor_code, ")");
        
        // The database's integrity was affected.
        case ADBC_STATUS_INTEGRITY:        
            return arrow::Status::IOError("[Integrity Error] ", message, " (", error.vendor_code, ")");

        // An error internal to the driver or database occurred.
        case ADBC_STATUS_INTERNAL:         
            return arrow::Status::IOError("[Internal Error] ", message, " (", error.vendor_code, ")");

        // An I/O error occurred.
        case ADBC_STATUS_IO:               
            return arrow::Status::IOError("[I/O Error] ", message, " (", error.vendor_code, ")");

        // The operation was cancelled, not due to a timeout.
        case ADBC_STATUS_CANCELLED:        
            return arrow::Status::Cancelled("[Cancelled] ", message, " (", error.vendor_code, ")");

        // The operation was cancelled due to a timeout.
        case ADBC_STATUS_TIMEOUT:          
            return arrow::Status::Cancelled("[Timeout] ", message, " (", error.vendor_code, ")");

        // Authentication failed.
        case ADBC_STATUS_UNAUTHENTICATED:  
            return arrow::Status::Invalid("[Unauthenticated] ", message, " (", error.vendor_code, ")");

        // The client is not authorized to perform the given operation.
        case ADBC_STATUS_UNAUTHORIZED:     
            return arrow::Status::Invalid("[Unauthorized] ", message, " (", error.vendor_code, ")");

        default:
            return arrow::Status::UnknownError("[Unknown] AdbcStatusCode: ", static_cast<int>(code));
    }
}

}

#define ADBC_RETURN_NOT_OK(adbc_fn, ...)             \
    do {                                             \
        AdbcError __e{};                             \
        const auto __c = adbc_fn(__VA_ARGS__, &__e); \
        if (__c != ADBC_STATUS_OK) {                 \
            auto __s = ::arrow::ToStatus(__c, __e);  \
            /* TODO: Release __e? */                 \
            return __s;                              \
        }                                            \
    } while(false)
