// Exécutable distinct du chronométrage. Interceptions des références
// directes de l'exécutable et du cœur lié statiquement, pas des frameworks.
#include "engine/Engine.h"
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <dlfcn.h>
#include <new>
#include <pthread.h>
#include <thread>
#include <unistd.h>
#include <os/lock.h>

namespace {
thread_local bool armed = false;
thread_local unsigned calls[5]{};
void hit(int i) noexcept { if (armed) ++calls[i]; }
#define VERIFY(x) do { if (!(x)) { std::fprintf(stderr,"%d %s\n",__LINE__,#x); std::exit(1); } } while (false)
}
void* operator new(size_t n) {
  hit(0);
  if (auto* p = std::malloc(n ? n : 1)) return p;
  throw std::bad_alloc();
}
void* operator new[](size_t n) { return ::operator new(n); }
void operator delete(void* p) noexcept { hit(1); std::free(p); }
void operator delete[](void* p) noexcept { ::operator delete(p); }
void operator delete(void* p, size_t) noexcept { ::operator delete(p); }
void operator delete[](void* p, size_t) noexcept { ::operator delete(p); }

// Les vrais symboles sont résolus avant le début du domaine mesuré.
#define PROBE(result,name,signature,arguments,category) \
  extern "C" result name signature { \
    static auto fn = reinterpret_cast<decltype(&name)>(dlsym(RTLD_NEXT,#name)); \
    if (!fn) std::abort(); \
    hit(category); \
    return fn arguments; \
  }
PROBE(int,pthread_mutex_lock,(pthread_mutex_t* m),(m),2)
PROBE(void,os_unfair_lock_lock,(os_unfair_lock_t m),(m),2)
PROBE(int,usleep,(useconds_t t),(t),3)
PROBE(ssize_t,write,(int fd,const void* ptr,size_t n),(fd,ptr,n),4)
PROBE(ssize_t,read,(int fd,void* ptr,size_t n),(fd,ptr,n),4)

int main() {
  using namespace sbd;
  pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
  os_unfair_lock lock = OS_UNFAIR_LOCK_INIT;
  for (int pass = 0; pass <= 1; ++pass) {
    armed = pass != 0;
    void* memory = ::operator new(256);
    ::operator delete(memory);
    pthread_mutex_lock(&m);
    pthread_mutex_unlock(&m);
    os_unfair_lock_lock(&lock);
    os_unfair_lock_unlock(&lock);
    usleep(1);
    char c = 0;
    write(-1,&c,1);
    read(-1,&c,1);
    armed = false;
  }
  for (auto& n : calls) { VERIFY(n); n = 0; }
  static_assert(std::atomic<uint64_t>::is_always_lock_free && std::atomic<uint32_t>::is_always_lock_free);
  auto e = std::make_unique<Engine>();
  VERIFY(e->prepare(48000,64));
  auto& channel = e->telemetry().observation;
  float l[257],r[257];
  const auto key = MidiEvent::noteOn(5,60,106);
  const auto block = [&] {
    armed = true;
    e->process(l,r,257,&key,1);
    armed = false;
    for (auto n : calls) VERIFY(!n);
  };
  for (int k = 0; k < 15; ++k) {
    VERIFY(channel.request(k));
    for (int i = 0; i < 32; ++i) {
      if (i%8 == 0) e->bankExchange().publish(std::make_unique<BankRef>(
          BankRef{FactoryBanks::get(i%16 ? "factory:metal" : "factory:basic")}));
      block();
      int dates = 0;
      while (auto packet = channel.front()) {
        VERIFY(packet->header.profile == k && k);
        dates += packet->header.count;
        channel.pop();
      }
      VERIFY(dates == (k == 6 || k == 7 ? 1 : k ? 257 : 0));
    }
    VERIFY(channel.request(0));
    const auto loss = channel.losses();
    for (int i = 0; i < 64; ++i) {
      block();
      VERIFY(!channel.front() && channel.losses() == loss);
    }
  }
  std::atomic<bool> done{false}, ready{false};
  std::thread consumer([&] {
    unsigned index = 0;
    while (!done.load()) {
      VERIFY(channel.request(index++ % 15));
      while (auto packet = channel.front()) {
        const auto h = packet->header;
        VERIFY(h.count && h.count <= 64 && h.profile >= 1 && h.profile <= 14);
        channel.pop();
      }
      ready.store(true);
    }
  });
  while (!ready.load()) std::this_thread::yield();
  for (int i = 0; i < 512; ++i) block();
  done.store(true);
  consumer.join();
  std::puts("U1M-RT PASS 1952/1952 témoins=5/5\nU1M-FERME blocs=960/960 en attente CPU");
}
