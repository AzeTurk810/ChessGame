#include "inc/server.hpp"
#include <cstdio>
#include <cstdlib>
#include <enet/enet.h>

void Server::serverInitilaze(void) {
    if (enet_initialize() != 0) {
        fprintf(stderr, "An error occured while intializing ENet. \n");
        abort();
    }
};

void Server::serverCreate(ENetAddress &address, int clients, int channels, int incoming, int outgoing) {
    address.host = ENET_HOST_ANY;
    address.port = 1267;
    server = enet_host_create(&address, clients, channels, incoming, outgoing);
    if (server == NULL) {
        fprintf(stderr, "An error occured while trying to create an ENet Server Host.\n");
        exit(EXIT_FAILURE);
    }
}

void Server::serverDeinitilaze(void) {
    enet_host_destroy(server);
    enet_deinitialize();
}

void Server::serverManaging(void) {
    while (true || enet_host_service(server, &event, 1000) > 0) {
        switch (event.type) {
        case ENET_EVENT_TYPE_CONNECT: {
            printf("A new client connected from %x:%u.\n", event.peer->address.host, event.peer->address.port);
            clientData *client = new clientData;
            client->id = 1;
            client->username = "sa";
            client->rating = 1500;
            event.peer->data = client;
            break;
        }
        case ENET_EVENT_TYPE_RECEIVE:
            printf("A packet of length %u conatining %s was received from %s on channel %u.\n", event.packet->dataLength, event.packet->data, event.peer->data, event.channelID);
            enet_packet_destroy(event.packet);
            break;
        case ENET_EVENT_TYPE_DISCONNECT:
            printf("%s disconnected.\n", event.peer->data);
            event.peer->data = NULL;
            break;
        }
    }
}

int main(int argc, char ** argv) {
    Server server;
    server.serverInitilaze();
    server.serverCreate(server.address, 32, 2, 0, 0);
    server.serverManaging();
    server.serverDeinitilaze();
}
