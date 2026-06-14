#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>

#define MAX_SIM_SOCK_CONNECTIONS 10
#define MAX_BUFF_SIZE 1024


void print_data(char* data, int n ) {
    for (int i = 0; i < n; i++) {
        printf("%c", data[i]);
    }
    printf("\n");
}


int main() {
    int connection_socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (connection_socket_fd == -1) {
        perror("error while creating a socket");
        return 1;
    }

    struct sockaddr_in addr = {  // создаем адрес для сокета. По сути добавляем роутинг, что для хост:порт отдавай в фд номер N, который соответствует сокеты sock
        .sin_family = AF_INET,
        .sin_port = htons(48000),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(connection_socket_fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {  // мапим сокет и адрес, чтобы ядро знало, что в случае tcp запроса на host:port запрос нужно отдавать в наш сокет
        perror("error while binding connection socket to adress");
        close(connection_socket_fd);
        return 1;
    }

    if (listen(connection_socket_fd, MAX_SIM_SOCK_CONNECTIONS) == -1) {
        perror("error while trying to listen");
        close(connection_socket_fd);
        return 1;
    }

    while (1) {
        struct sockaddr_in client_connection_addr;
        socklen_t socket_size = sizeof(client_connection_addr);
        int client_fd = accept(connection_socket_fd, (struct sockaddr*)&client_connection_addr, &socket_size);
        if (client_fd == -1) {
            perror("error while accepting request from queue");
            return 1;
        }

        char data_buff[MAX_BUFF_SIZE];
        size_t n = read(client_fd, &data_buff, MAX_BUFF_SIZE);
        print_data(data_buff, n);

        char response[] = "Привет другалек!";
        ssize_t res_n = write(client_fd, &response, sizeof(response));

        close(client_fd);
    }

    
    return 0;
}
