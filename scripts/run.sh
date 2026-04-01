#!/bin/bash

echo "Compilando backend C..."
gcc backend/api_server.c backend/transacao.c -o backend_server -lmicrohttpd -ljson-c

echo "Compilando frontend Go..."
cd frontend
go mod tidy
go build -o frontend
cd ..

echo "Iniciando sistema..."
./backend_server &
./frontend &
