/////////////////////////////////////////////////
// File: server.cpp
// Author: Alex Buermann
// Copyright 2026
/////////////////////////////////////////////////

#include "server.hpp"

#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <sys/socket.h>
#include <unistd.h>

Server::Server(int port)
    : m_port(port)
{
}

void Server::run()
{
   int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

   if (serverSocket < 0)
   {
      std::cerr << "Failed to create socket\n";
      return;
   }

   sockaddr_in address{};
   address.sin_family = AF_INET;
   address.sin_addr.s_addr = INADDR_ANY;
   address.sin_port = htons(m_port);

   if (bind(serverSocket,
            reinterpret_cast<sockaddr*>(&address),
            sizeof(address)) < 0)
   {
      std::cerr << "Bind failed\n";
      close(serverSocket);
      return;
    }

   if (listen(serverSocket, 10) < 0)
   {
      std::cerr << "Listen failed\n";
      close(serverSocket);
      return;
   }

   std::cout << "Listening on port " << m_port << '\n';

   while (true)
   {
      int clientSocket = accept(serverSocket, nullptr, nullptr);

      if (clientSocket < 0)
      {
         continue;
      }

      char buffer[4096] = {};

      ssize_t bytesRead =
         read(clientSocket, buffer, sizeof(buffer) - 1);

      if (bytesRead > 0)
      {
         std::cout << "Request:\n";
         std::cout << buffer << '\n';
      }

      const char* response =
         "HTTP/1.1 200 OK\r\n"
         "Content-Type: text/plain\r\n"
         "Content-Length: 13\r\n"
         "\r\n"
         "Hello, World!";

      send(
         clientSocket,
         response,
         std::strlen(response),
         0);

      close(clientSocket);
   }
}

