#include <string>
#pragma ONCE
#include <enet/enet.h>

class Server {

  private:
    struct clientData {
        int id;
        std::string username;
        int rating;
    };
  public:
    ENetHost *server;
    ENetAddress address;
    ENetEvent event;
    void serverCreate(ENetAddress &address, int clients, int channels, int incomingBandWidth, int outcomingBandWidth);
    void serverInitilaze(void);
    void serverDeinitilaze(void);
    void serverManaging(void);
};
