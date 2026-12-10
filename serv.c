#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "list.h"

#ifndef PORT
#define PORT 9001
#endif

#define BUF_SIZE 1024
#define ACK "ACK: "

static volatile sig_atomic_t keep_running = 1;
static int g_server_sock = -1;
static int g_client_sock = -1;
static list_t *g_list = NULL;

static void handle_sigint(int sig) {
    (void)sig;
    keep_running = 0;
}

static void cleanup_resources(void) {
    if (g_client_sock >= 0) {
        close(g_client_sock);
        g_client_sock = -1;
    }
    if (g_server_sock >= 0) {
        close(g_server_sock);
        g_server_sock = -1;
    }
    if (g_list != NULL) {
        list_free(g_list);
        g_list = NULL;
    }
}

int main(void) {
    signal(SIGINT, handle_sigint);

    g_server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (g_server_sock < 0) {
        perror("socket failed");
        return EXIT_FAILURE;
    }

    int opt = 1;
    setsockopt(g_server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in servAddr;
    memset(&servAddr, 0, sizeof(servAddr));
    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(PORT);
    servAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(g_server_sock, (struct sockaddr *)&servAddr, sizeof(servAddr)) < 0) {
        perror("bind failed");
        cleanup_resources();
        return EXIT_FAILURE;
    }

    if (listen(g_server_sock, 1) < 0) {
        perror("listen failed");
        cleanup_resources();
        return EXIT_FAILURE;
    }

    g_list = list_alloc();
    if (g_list == NULL) {
        fprintf(stderr, "list_alloc failed\n");
        cleanup_resources();
        return EXIT_FAILURE;
    }

    while (keep_running) {
        g_client_sock = accept(g_server_sock, NULL, NULL);
        if (g_client_sock < 0) {
            if (!keep_running) {
                break;
            }
            perror("accept failed");
            continue;
        }

        char buf[BUF_SIZE];
        char sbuf[BUF_SIZE];

        while (keep_running) {
            memset(buf, 0, sizeof(buf));
            memset(sbuf, 0, sizeof(sbuf));

            ssize_t n = recv(g_client_sock, buf, sizeof(buf) - 1, 0);
            if (n <= 0) {
                break;
            }
            buf[n] = '\0';

            char *token = strtok(buf, " ");
            if (token == NULL) {
                snprintf(sbuf, sizeof(sbuf), "Invalid command");
            } else if (strcmp(token, "exit") == 0) {
                cleanup_resources();
                return 0;
            } else if (strcmp(token, "print") == 0) {
                char *str = listToString(g_list);
                snprintf(sbuf, sizeof(sbuf), "%s", str ? str : "NULL");
            } else if (strcmp(token, "get_length") == 0) {
                int len = list_length(g_list);
                snprintf(sbuf, sizeof(sbuf), "Length = %d", len);
            } else if (strcmp(token, "add_back") == 0) {
                char *arg1 = strtok(NULL, " ");
                if (arg1 != NULL) {
                    int val = atoi(arg1);
                    list_add_to_back(g_list, val);
                    snprintf(sbuf, sizeof(sbuf), "%s%d", ACK, val);
                } else {
                    snprintf(sbuf, sizeof(sbuf), "Missing value for add_back");
                }
            } else if (strcmp(token, "add_front") == 0) {
                char *arg1 = strtok(NULL, " ");
                if (arg1 != NULL) {
                    int val = atoi(arg1);
                    list_add_to_front(g_list, val);
                    snprintf(sbuf, sizeof(sbuf), "%s%d", ACK, val);
                } else {
                    snprintf(sbuf, sizeof(sbuf), "Missing value for add_front");
                }
            } else if (strcmp(token, "add_position") == 0) {
                char *arg1 = strtok(NULL, " ");
                char *arg2 = strtok(NULL, " ");
                if (arg1 != NULL && arg2 != NULL) {
                    int idx = atoi(arg1);
                    int val = atoi(arg2);
                    list_add_at_index(g_list, val, idx);
                    snprintf(sbuf, sizeof(sbuf), "%s%d at %d", ACK, val, idx);
                } else {
                    snprintf(sbuf, sizeof(sbuf), "Usage: add_position <index> <value>");
                }
            } else if (strcmp(token, "remove_back") == 0) {
                int removed = list_remove_from_back(g_list);
                snprintf(sbuf, sizeof(sbuf), "Removed: %d", removed);
            } else if (strcmp(token, "remove_front") == 0) {
                int removed = list_remove_from_front(g_list);
                snprintf(sbuf, sizeof(sbuf), "Removed: %d", removed);
            } else if (strcmp(token, "remove_position") == 0) {
                char *arg1 = strtok(NULL, " ");
                if (arg1 != NULL) {
                    int idx = atoi(arg1);
                    int removed = list_remove_at_index(g_list, idx);
                    snprintf(sbuf, sizeof(sbuf), "Removed: %d", removed);
                } else {
                    snprintf(sbuf, sizeof(sbuf), "Usage: remove_position <index>");
                }
            } else if (strcmp(token, "get") == 0) {
                char *arg1 = strtok(NULL, " ");
                if (arg1 != NULL) {
                    int idx = atoi(arg1);
                    int elem = list_get_elem_at(g_list, idx);
                    snprintf(sbuf, sizeof(sbuf), "Element at %d: %d", idx, elem);
                } else {
                    snprintf(sbuf, sizeof(sbuf), "Usage: get <index>");
                }
            } else {
                snprintf(sbuf, sizeof(sbuf), "Unknown command: %s", token);
            }

            if (send(g_client_sock, sbuf, strlen(sbuf), 0) < 0) {
                break;
            }
        }

        if (g_client_sock >= 0) {
            close(g_client_sock);
            g_client_sock = -1;
        }
    }

    cleanup_resources();
    return 0;
}
