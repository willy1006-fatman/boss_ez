// run solve() on a 512MB stack (-pthread: old glibc)
#include <pthread.h>
void solve();
int main() {
  pthread_attr_t a; pthread_t t;
  pthread_attr_init(&a);
  pthread_attr_setstacksize(&a, 1 << 29);
  pthread_create(&t, &a, [](void *) -> void * {
    return solve(), nullptr; }, nullptr);
  pthread_join(t, nullptr);
}
