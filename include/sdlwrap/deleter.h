#ifndef DELETER_H_
#define DELETER_H_

#include <memory>

namespace SDLWrap {

// Calls an SDL "destroy" function when a std::unique_ptr goes out of scope.
// Example: std::unique_ptr<SDL_Window, Deleter<SDL_DestroyWindow>>
template <auto DestroyFn>
struct Deleter {
  template <typename T>
  void operator()(T* ptr) const {
    DestroyFn(ptr);
  }
};

template <typename T, auto DestroyFn>
using UniquePtr = std::unique_ptr<T, Deleter<DestroyFn>>;

} // namespace SDLWrap

#endif // DELETER_H_
