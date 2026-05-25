#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    char buffer[1024];
    int bytes_received;

    FILE *fp;

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    bind(server_fd,
        (struct sockaddr*)&server_addr,
        sizeof(server_addr));

    // Listen
    listen(server_fd, 5);

    printf("Waiting for Client...\n");

    // Accept client
    addr_size = sizeof(client_addr);

    client_fd = accept(server_fd,
                      (struct sockaddr*)&client_addr,
                      &addr_size);

    printf("Client Connected\n");

    // Open file to store data
    fp = fopen("received.txt", "w");

    // Receive file data
    while((bytes_received =
          recv(client_fd, buffer, sizeof(buffer), 0)) > 0)
    {
        fwrite(buffer, 1, bytes_received, fp);
    }

    printf("File Transfer Successful\n");

    fclose(fp);

    close(client_fd);
    close(server_fd);

    return 0;
}
