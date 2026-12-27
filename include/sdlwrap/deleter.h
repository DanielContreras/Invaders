#ifndef DELETER_H_
#define DELETER_H_

#include <memory>

namespace SDLWrap {

/// Makes a std::unique_ptr call an SDL "destroy" function instead of `delete`.
///
/// UniquePtr is the short way to use it.
///
/// @tparam DestroyFn The function to call, like `SDL_DestroyWindow`.
template <auto DestroyFn>
struct Deleter {
  /// Destroys the object. The std::unique_ptr calls this.
  template <typename T>
  void operator()(T* ptr) const {
    DestroyFn(ptr);
  }
};

/// A std::unique_ptr for something that SDL created.
///
/// For example: `UniquePtr<SDL_Window, SDL_DestroyWindow>`.
///
/// @tparam T SDL's type.
/// @tparam DestroyFn The function that frees it.
template <typename T, auto DestroyFn>
using UniquePtr = std::unique_ptr<T, Deleter<DestroyFn>>;

} // namespace SDLWrap

#endif // DELETER_H_
