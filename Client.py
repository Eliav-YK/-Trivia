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

def parse_server_response(response_bytes):
    try:
        code, length = struct.unpack('>BI', response_bytes[:5])
        json_data = response_bytes[5:5+length].decode()
        response_json = json.loads(json_data)

        print(f"Response Code: {code}")
        print(f"Response Content: {response_json}")

        message = response_json.get("message", "")
        if "already exists" in message:
            print("The user already exists. You cannot sign up with this username.")
        elif "registered successfully" in message:
            print("Successfully registered!")
        elif "login successful" in message:
            print("Successfully logged in!")
        elif "wrong password" in message:
            print("Wrong password.")
        elif "user not found" in message:
            print("User not found.")
        elif "already connected" in message:
            print("The user is already connected from another device.")
        elif "connected users" in message:
            print(f"Connected users: {response_json.get('users', [])}")
        else:
            print("ℹGeneral response:", message)
    except Exception as e:
        print(f"Error parsing server response: {e}")

# main function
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
        print(f"📤 Sent: {data}")

        response = client_socket.recv(4096)
        parse_server_response(response)

        client_socket.close()
    except Exception as e:
        print(f"Communication error: {e}")

if __name__ == "__main__":
    main()
