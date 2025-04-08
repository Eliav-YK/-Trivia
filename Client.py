import socket

IP = "127.0.0.1"
def main():
    port = int(input("add port: "))
    if not (1024 <= port <= 65535):
        print("port number must be between 1024 and 65535")
        return
    try:
        client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        client_socket.connect((IP, port))
        response = client_socket.recv(5).decode()
        print(f"Received: {response}")
        if response == "Hello":
            client_socket.sendall("Hello".encode())

        client_socket.close()
    except Exception as e:
        print(f"Socket error: {e}")

if __name__ == "__main__":
    main()
