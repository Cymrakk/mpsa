// fix C++03 for ImGui 1.89.9
#pragma once

#define constexpr
#define nullptr 0
#define CONCAT_IMPL(x, y) x##y
#define CONCAT(x, y) CONCAT_IMPL(x, y)
#define static_assert(expr, msg) typedef char CONCAT(static_assertion_, __LINE__)[(expr) ? 1 : -1]
