// Binder's socket is shared by all receivers in a process. Keep just the files
// read ahead for other messages, under Local::fl. A wiped Local starts empty.
#pragma once
struct PendingFds {
  static constexpr unsigned capacity=1024;
  unsigned n;
  struct { u64 id; int fd; } entries[capacity];

  bool put(u64 id,int fd){
    if(n==capacity)return false;
    entries[n++]={id,fd};
    return true;
  }
  int take(u64 id){
    for(unsigned i=0;i<n;i++)if(entries[i].id==id){
      int fd=entries[i].fd;
      entries[i]=entries[--n]; // the message number, not the order, identifies a file
      return fd;
    }
    return -1;
  }
};
