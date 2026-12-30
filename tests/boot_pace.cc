// c++ -std=c++20 tests/boot_pace.cc -o /tmp/boot_pace && /tmp/boot_pace
#include "../runtime/boot_pace.h"
#include "../native/boot_rate.h"
#include <assert.h>

int main(){
  constexpr unsigned long ms=1000000, now=5000*ms;
  BootPace a{};
  assert(!boot_delay(a,now,true,1)); // non-target guest
  a.until=now+45000*ms;
  assert(!boot_delay(a,0,true,1)); // no monotonic clock
  assert(!boot_delay(a,now,true,1));
  assert(!boot_delay(a,now,false,2)); // independent service queue
  assert(boot_delay(a,now+10*ms,true,3)==110*ms);
  assert(boot_delay(a,now,false,4)==35*ms);
  assert(boot_delay(a,now,true,5)!=boot_delay(a,now,true,6));
  for(int i=0;i<256;i++){
    assert(boot_delay(a,now,true,i)<=240*ms);
    assert(boot_delay(a,now,false,i)<=105*ms);
  }
  assert(!boot_delay(a,now+500*ms,true,1)); // no unbounded debt
  assert(!boot_delay(a,now+500*ms,false,1));
  assert(!boot_delay(a,a.until-1,true,1));
  assert(!boot_delay(a,a.until-1,true,1)); // a slot beyond the deadline
  assert(!boot_delay(a,a.until,false,1));
  a.finished=1;
  assert(!boot_delay(a,now,true,1));
  assert(!boot_delay(a,now,false,1));

  static_assert(boot_rate(0,true)==30 && boot_rate(0,false)==0);
  static_assert(boot_rate(120,true)==30 && boot_rate(120,false)==120);
  static_assert(boot_rate(15,true)==15 && boot_rate(15,false)==15);
}
