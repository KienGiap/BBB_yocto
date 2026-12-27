# TCP socket demo

`serverdemo.cpp` and `clientdemo.cpp` demonstrate TCP socket programming on IPV4

## What the programs do

- **Server (`serverdemo.cpp`):** Creates a TCP socket accepts one client at a
  time, receives bytes, prints them, and sends the same bytes back.
- **Client (`clientdemo.cpp`):** Creates a TCP socket. It reads space-separated hexadecimal bytes from standard input,
  sends them, then prints the echoed bytes.
- **`send_all()`:** It loops until all bytes are sent and retries
  when interrupted by a signal (`EINTR`).
## TCP connect

![TCP connect](evidence/ex8_1.png)
## Implement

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
1. Start serverdemo(BBB), 
2. Start clientdemo(macos)
3. On the client, frame format: [SID] [DID/SF] [PayloadE]

Ex: 10 02 03

We can also use **Wireshark** Application to trace the ethernet package:

![Wireshark](evidence/ex8_wireshark.png)