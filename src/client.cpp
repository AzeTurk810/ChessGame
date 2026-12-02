#include "inc/client.hpp"
#include <cstdio>
#include <cstdlib>
#include <enet/enet.h>

void client::clientCreate(void) {
    client = enet_host_create(NULL, 1, 2, 0, 0);
    if (client == NULL) {
        fprintf(stderr, "An error occurred while trying to create an ENet client host.\n");
        exit(EXIT_FAILURE);
    }
}

void client::clientRemove(void) {
    enet_host_destroy(client);
}

void client::clientInitilaze(void) {
    if (enet_initialize() != 0) {
        fprintf(stderr, "An error occurred while initializing ENet.\n");
        exit(EXIT_FAILURE);
    }
}

void client::clientDeinitilaze(void) {
    enet_deinitialize();
}
