import socket

IP = "127.0.0.1"
PORT = 1252

def main():
    if not (1024 <= PORT <= 65535):
        print("Error: Port number must be between 1024 and 65535")
        return

    try:
        client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        client_socket.connect((IP, PORT))
        message = "Hello"
        client_socket.sendall(message.encode())
        response = client_socket.recv(5).decode()
        print(f"Received: {response}")
        if response == "Hello":
            client_socket.sendall("Hello".encode())

        client_socket.close()

    except Exception as e:
        print(f"socket error: {e}")

if __name__ == "__main__":
    main()
