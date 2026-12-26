# TCP socket demo

`serverdemo.cpp` and `clientdemo.cpp` demonstrate TCP socket programming on
IPv4. TCP provides a reliable, ordered **byte stream** between the programs.
It does not preserve message boundaries, so each `recv()` may return part or
all of the bytes sent. This example sends raw bytes and echoes back every
chunk the server receives.

## What the programs do

- **Server (`serverdemo.cpp`):** creates an IPv4 TCP socket with
  `socket(AF_INET, SOCK_STREAM, 0)`, binds it to port `13400` on all local
  interfaces (`INADDR_ANY`), and calls `listen()`. It accepts one client at a
  time, receives bytes, prints them, and sends the same bytes back.
- **Client (`clientdemo.cpp`):** creates an IPv4 TCP socket and uses
  `connect()` to the server address configured by `IP_ADDRESS` on port
  `13400`. It reads space-separated hexadecimal bytes from standard input,
  sends them, then prints the echoed bytes.
- **`send_all()`:** both programs use this helper because `send()` may accept
  fewer bytes than requested. It loops until all bytes are sent and retries
  when interrupted by a signal (`EINTR`).
- **End of input:** after sending, the client calls `shutdown(..., SHUT_WR)`.
  This tells the server no more bytes will be sent, while still allowing the
  client to receive the echo. The server sees this as `recv()` returning `0`.
  It then closes that client connection and waits for another one.

## Connection and data sequence

```mermaid
sequenceDiagram
    participant C as Client
    participant S as Server
    C->>C: socket(AF_INET, SOCK_STREAM)
    S->>S: socket(AF_INET, SOCK_STREAM)
    S->>S: bind(INADDR_ANY, port 13400)
    S->>S: listen()
    C->>S: connect(server IP, port 13400)
    S->>S: accept() returns client socket
    C->>C: Read hex input and convert to bytes
    C->>S: send_all(bytes)
    C->>S: shutdown(SHUT_WR) — no more client data
    S->>S: recv(bytes), print bytes
    S-->>C: send_all(received bytes) — echo
    C->>C: recv() and print echoed bytes
    S->>S: recv() returns 0; close client socket
    C->>C: recv() returns 0; close client socket
```

## Connect and send flow

```mermaid
flowchart TD
    A[Start server] --> B[Create TCP socket]
    B --> C[Bind port 13400]
    C --> D[Listen for connections]
    D --> E[Accept a client]
    E --> F[Receive bytes]
    F --> G{Connection still open?}
    G -->|Bytes received| H[Print bytes and echo with send_all]
    H --> F
    G -->|recv returns 0| I[Close client socket]
    I --> E

    J[Start client] --> K[Create TCP socket]
    K --> L[Connect to configured server IP and port]
    L --> M[Read hex input and convert to bytes]
    M --> N[Send all bytes]
    N --> O[Shutdown sending side]
    O --> P[Receive and print echo until EOF]
    P --> Q[Close client socket]
```

## Running

Start the server on the target machine first. Then run the client on a machine
that can reach it, setting `IP_ADDRESS` in `clientdemo.cpp` to the target's
reachable IPv4 address. Both programs use TCP port `13400`; ensure the network
and firewall allow the client to connect to that port.
