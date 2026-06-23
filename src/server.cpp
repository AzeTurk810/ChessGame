#include "inc/server.hpp"
#include <cstdio>
#include <cstdlib>
#include <enet/enet.h>

inline void Server::serverInitilaze(void) {
    if (enet_initialize() != 0)  {
        fprintf(stderr, "An error occured while intializing ENet. \n");
        abort();
    }
};

inline void Server::serverCreate(ENetHost *server, ENetAddress &address, int clients, int channels, int incoming, int outgoing) {
    address.host = ENET_HOST_ANY;
    address.port = 1267;
    server = enet_host_create(&address, clients, channels, incoming, outgoing);
    if (server == NULL) {
        fprintf(stderr, "An error occured while trying to create an ENet Server Host.\n");
        exit(EXIT_FAILURE);
    }
}

inline void Server::serverDeinitilaze(void) {
    enet_deinitialize();
}
