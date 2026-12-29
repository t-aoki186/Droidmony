// c++ -std=c++20 tests/pending_fds.cc -o /tmp/pending_fds && /tmp/pending_fds
#include <cassert>
#include <cstdint>
using u64=std::uint64_t;
#include "../runtime/pending_fds.h"

int main(){
  PendingFds files{};
  assert(files.take(1)==-1); // usual case, read directly from the socket
  const u64 high=(u64{1}<<48)|1;
  assert(files.put(1,0)); // descriptor zero is valid
  assert(files.put(17,42));
  assert(files.put(high,73));
  assert(files.take(33)==-1);
  assert(files.take(1)==0);
  assert(files.take(1)==-1);
  assert(files.take(high)==73); // moved into the first slot
  assert(files.take(17)==42);
  assert(files.n==0);

  for(int i=0;i<1024;i++)assert(files.put(i+1,i));
  assert(!files.put(high,4000));
  assert(files.take(high)==-1);
  assert(files.take(512)==511);
  assert(files.put(high,4001));
  for(int i=1023;i>=0;i--)if(i!=511)assert(files.take(i+1)==i);
  assert(files.take(high)==4001);
  assert(files.n==0);

  assert(files.put(1,99));
  files={}; // the process-local mapping is cleared on fork
  assert(files.take(1)==-1);
}
