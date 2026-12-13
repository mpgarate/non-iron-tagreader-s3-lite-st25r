#pragma once
namespace esphome {
template<typename... T> class Trigger {
 public:
  virtual ~Trigger() = default;
  virtual void trigger(T... values) { (void) sizeof...(values); }
};
}
