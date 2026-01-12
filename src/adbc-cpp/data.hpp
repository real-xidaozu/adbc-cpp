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

#include <memory>

namespace adbc {

template <typename T>
struct ArrowDeleter {
    void operator()(T* data) {
        if (data != nullptr) {
            if (data->release) {
                data->release(data);
            }
        }

        data = nullptr;
    }
};

template <typename T>
inline auto make_data()
{
    return std::unique_ptr<T, ArrowDeleter<T>>{new T(), ArrowDeleter<T>()};
}

}
