#include "tasy_error.hpp"

namespace tasy {
    extern inline void unreachable(void);
    extern inline void debugbreak_unreachable(const std::string_view message);

    extern inline bool expect(const bool condition);
    extern inline bool expect_not(const bool condition);
    
    extern inline bool expect_never(const bool condition);
    extern inline bool expect_always(const bool condition);
    
    tasy_noreturn extern inline void exit_success(void);
    tasy_noreturn extern inline void exit_failure(void);
    tasy_noreturn extern inline void debugbreak_fail(void);

    tasy_noreturn extern inline void debugbreak_fail_message(const std::string_view message);

    extern inline void debugbreak_fail_if(const bool condition);
    extern inline void debugbreak_fail_unless(const bool condition, const std::string_view message);

    tasy_noreturn extern inline void unimplemented_fail(const std::string_view message);
}