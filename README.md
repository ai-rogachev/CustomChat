# CustomChat

A real-time chat application with a C++ WebSocket server and a React frontend.

CustomChat is a personal software engineering project focused on exploring WebSocket communication, asynchronous networking in C++, and integration between a native backend and a web-based frontend.

The project builds on earlier experiments with client-server application design and introduces WebSocket as the communication layer for real-time messaging.

## Features

- Real-time messaging over WebSocket
- User login and session handling
- Public chat rooms
- Room creation and participation management
- Notifications about users joining and leaving rooms
- JSON-based client-server communication
- Message encryption using an ECDH-based session key exchange

## Architecture

The application consists of two main parts:

**C++ Backend**
- Asynchronous WebSocket server
- Connection handling based on Boost.Asio and Boost.Beast
- Separate socket abstraction and chat application logic
- Command-based request processing
- Dedicated request and response classes
- Thread-safe data structures for managing shared state

**React Frontend**
- React-based user interface
- WebSocket communication encapsulated in a separate ChatEngine module
- UI components separated from network communication logic
- JSON message serialization and deserialization

## Technology Stack

**Backend:** C++14, Boost.Asio, Boost.Beast, RapidJSON, Crypto++

**Frontend:** JavaScript, React 17, React Router

**Build System:** CMake

## Project Goals

The main goals of this project were:

- Explore WebSocket-based client-server communication.
- Implement asynchronous networking in C++.
- Integrate a C++ backend with a React frontend.
- Practice modular application design and separation of responsibilities.
- Explore session key exchange and message encryption.

## Project Status

Completed. No active development is planned.