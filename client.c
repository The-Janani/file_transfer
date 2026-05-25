#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

int main()
{
    int client_fd;
    struct sockaddr_in server_addr;

    char buffer[1024];
    int bytes_read;

    FILE *fp;

    // Create socket
    client_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect
    connect(client_fd,
           (struct sockaddr*)&server_addr,
           sizeof(server_addr));

    // Open file
    fp = fopen("sample.txt", "r");

    // Read and send file data
    while((bytes_read =
          fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        send(client_fd, buffer, bytes_read, 0);
    }

    printf("File Transfer Successful\n");

    fclose(fp);

    close(client_fd);

    return 0;
}
