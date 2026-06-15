/////////////////////////////////////////////////
// File: server.hpp
// Author: Alex Buermann
// Copyright 2026
/////////////////////////////////////////////////

#pragma once

class Server
{
public:
   explicit Server(int a_port);

   void run();

private:
   int m_port;
};
