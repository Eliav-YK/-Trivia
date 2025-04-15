import socket
import json
import struct

IP = "127.0.0.1"

LOGIN_CODE = 114
SIGNUP_CODE = 115

def build_message(code, data_json):
    data_bytes = json.dumps(data_json).encode() 
    length = len(data_bytes)
    header = struct.pack('>BI', code, length) 
    return header + data_bytes

def main():
    port = int(input("Enter port: "))
    if not (1024 <= port <= 65535):
        print("Port must be between 1024 and 65535")
        return

    print("Choose action:")
    print("1 - Login")
    print("2 - Signup")
    action = input("Enter option: ")

    if action == "1":
        code = LOGIN_CODE
        username = input("Username: ")
        password = input("Password: ")
        data = {"username": username, "password": password}

    elif action == "2":
        code = SIGNUP_CODE
        username = input("Username: ")
        password = input("Password: ")
        mail = input("Email: ")
        data = {"username": username, "password": password, "mail": mail}

    else:
        print("Invalid option")
        return

    message = build_message(code, data)

    try:
        client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        client_socket.connect((IP, port))

        client_socket.sendall(message)
        print(f"Sent: {data}")

        response = client_socket.recv(1024)
        print("Received response:")
        print(response)

        client_socket.close()
    except Exception as e:
        print(f"Socket error: {e}")

if __name__ == "__main__":
    main()
