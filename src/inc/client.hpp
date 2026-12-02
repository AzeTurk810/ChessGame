#pragma ONCE
#include <enet/enet.h>

class client {
    ENetHost *client;

  public:
    void clientInitilaze(void);
    void clientCreate(void);
    void clientRemove(void);
    void clientDeinitilaze(void);
};
