#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#ifndef PORT
#define PORT 9001
#endif

#ifndef MAX_COMMAND_LINE_LEN
#define MAX_COMMAND_LINE_LEN 1024
#endif

char *getCommandLine(char *command_line) {
    do {
        if ((fgets(command_line, MAX_COMMAND_LINE_LEN, stdin) == NULL) && ferror(stdin)) {
            fprintf(stderr, "fgets error\n");
            exit(EXIT_FAILURE);
        }
    } while (command_line[0] == '\n');

    size_t len = strlen(command_line);
    if (len > 0 && command_line[len - 1] == '\n') {
        command_line[len - 1] = '\0';
    }
    return command_line;
}

int main(void) {
    int sockID = socket(AF_INET, SOCK_STREAM, 0);
    if (sockID < 0) {
        perror("socket failed");
        return EXIT_FAILURE;
    }

    struct sockaddr_in servAddr;
    memset(&servAddr, 0, sizeof(servAddr));
    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(PORT);
    servAddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (connect(sockID, (struct sockaddr *)&servAddr, sizeof(servAddr)) < 0) {
        perror("connect failed");
        close(sockID);
        return EXIT_FAILURE;
    }

    char buf[MAX_COMMAND_LINE_LEN];
    char copy_buf[MAX_COMMAND_LINE_LEN];
    char responseData[MAX_COMMAND_LINE_LEN];

    while (1) {
        printf("Enter Command (or menu): ");
        fflush(stdout);
        getCommandLine(buf);

        strncpy(copy_buf, buf, sizeof(copy_buf) - 1);
        copy_buf[sizeof(copy_buf) - 1] = '\0';

        char *token = strtok(copy_buf, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "menu") == 0) {
            printf("COMMANDS:\n"
                   "---------\n"
                   "1. print\n"
                   "2. get_length\n"
                   "3. add_back <value>\n"
                   "4. add_front <value>\n"
                   "5. add_position <index> <value>\n"
                   "6. remove_back\n"
                   "7. remove_front\n"
                   "8. remove_position <index>\n"
                   "9. get <index>\n"
                   "10. exit\n");
            continue;
        }

        ssize_t sent = send(sockID, buf, strlen(buf), 0);
        if (sent < 0) {
            perror("send failed");
            break;
        }

        if (strcmp(token, "exit") == 0) {
            close(sockID);
            return 0;
        }

        memset(responseData, 0, sizeof(responseData));
        ssize_t recvd = recv(sockID, responseData, sizeof(responseData) - 1, 0);
        if (recvd <= 0) {
            printf("\nServer closed connection.\n");
            break;
        }
        responseData[recvd] = '\0';

        printf("\nSERVER RESPONSE: %s\n", responseData);
        memset(buf, 0, sizeof(buf));
    }

    close(sockID);
    return 0;
}
