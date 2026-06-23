#pragma ONCE
#include <enet/enet.h>

class Server {
    ENetAddress address;
    ENetHost *server;

  private:
  public:
    inline void serverCreate(ENetHost *server, ENetAddress &address, int clients, int channels, int incomingBandWidth, int outcomingBandWidth);
    inline void serverInitilaze(void);
    inline void serverDeinitilaze(void);
};
