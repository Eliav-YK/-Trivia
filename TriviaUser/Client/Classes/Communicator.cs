using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading;
using System.Net;
using System.Net.Sockets;
using Newtonsoft.Json;
using System.Windows.Interop;


namespace Client
{
    public class Communicator
    {
        IPAddress ipAddr;
        IPEndPoint localEndPoint;
        Socket sender;
        public static string ParseJsonFromResponse(byte[] buffer, int length)
        {
            if (length < 7) return "{}";
            return Encoding.UTF8.GetString(buffer, 7, length - 7);
        }

        public Communicator(string Ip, int port)
        {
            ipAddr = System.Net.IPAddress.Parse(Ip);
            localEndPoint = new IPEndPoint(ipAddr, port);

            // Creation TCP/IP Socket using  
            // Socket Class Costructor 
            sender = new Socket(ipAddr.AddressFamily,
                       SocketType.Stream, ProtocolType.Tcp);
            try
            {
                sender.Connect(localEndPoint);
            }
            catch
            {
                throw;
            }
        }
        public string EscapeStringValue(string value)
        {

            StringBuilder output = new StringBuilder(value.Length);
            for (int i = 0; i < value.Length; i++)
            {
                switch (value[i])
                {
                    case '\r':
                        break;

                    case '\n':
                        break;

                    default:
                        output.Append(value[i]);
                        break;
                }
            }

            return output.ToString();
        }
        public KeyValuePair<bool, string> SignupRequest(string Information)
        {
            Information.Replace("\n", "");
            Information.Replace("\r", "");
            byte[] messageSent = Encoding.ASCII.GetBytes(Information);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);
            string jsonCode = ParseJsonFromResponse(messageReceived, byteRecv);
            Response jsonResp = JsonConvert.DeserializeObject<Response>(jsonCode);
            KeyValuePair<bool, string> ret = new KeyValuePair<bool, string>(SignupServerMessage(messageReceived), jsonResp.response);
            return ret;
        }
        public KeyValuePair<bool, string> LoginRequest(string Information)
        {
            Information.Replace("\n", "");
            Information.Replace("\r", "");
            byte[] messageSent = Encoding.ASCII.GetBytes(Information);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);
            string jsonCode = ParseJsonFromResponse(messageReceived,byteRecv);
            Response l = JsonConvert.DeserializeObject<Response>(jsonCode);
            KeyValuePair<bool, string> ret = new KeyValuePair<bool, string>(LoginServerMessage(messageReceived), l.response);
            return ret;
        }
        public QuestionAnswerData GetQuestionAnswer(string information)
        {
            information = information.Replace("\n", "").Replace("\r", "");

            byte[] messageSent = Encoding.ASCII.GetBytes(information);
            int byteSent = sender.Send(messageSent);

            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);

            string recv = WaitForGameAdmin.ParseJsonFromResponse(messageReceived, byteRecv);

            int jsonStartIndex = recv.IndexOf('{');
            if (jsonStartIndex < 0)
            {
                return null;
            }

            string jsonPart = recv.Substring(jsonStartIndex);

            try
            {
                var questionAnswer = JsonConvert.DeserializeObject<QuestionAnswerData>(jsonPart);
                return questionAnswer;
            }
            catch (JsonException ex)
            {
                // Log or handle parse error gracefully
                Console.WriteLine($"JSON parsing error: {ex.Message}");
                return null; // or throw, or return default QuestionAnswerData object
            }
        }


        public bool LoginServerMessage(byte[] msg)
        {
            string jsonCode = ParseJsonFromResponse(msg,msg.Length);
            Response l = JsonConvert.DeserializeObject<Response>(jsonCode);

            switch (l.response)
            {
                case ServerCodes.LoginFail:
                    return false;
                case ServerCodes.LoginWrong:
                    return false;
                case ServerCodes.LoginAlreadyConnected:
                    return false;
                case ServerCodes.LoginSuccess:
                    return true;
                default:
                    return false;
            }
        }
        public bool SignupServerMessage(byte[] msg)
        {
            string jsonCode = ParseJsonFromResponse(msg,msg.Length);
            Response s = JsonConvert.DeserializeObject<Response>(jsonCode);

            switch (s.response)
            {
                case ServerCodes.SignUpEmail:
                    return false;
                case ServerCodes.SignUpPassword:
                    return false;
                case ServerCodes.SignUpUsernameExists:
                    return false;
                case ServerCodes.SignUpSuccess:
                    return true;
                default:
                    return false;
            }
        }

        public bool SignoutRequest(string Information)
        {
            JsonSignoutRequest value = new JsonSignoutRequest
            {
                type = "signout",
                username = Information
            };
            string request = Newtonsoft.Json.JsonConvert.SerializeObject(value, new Newtonsoft.Json.JsonSerializerSettings
            {
                NullValueHandling = Newtonsoft.Json.NullValueHandling.Ignore,
                Formatting = Newtonsoft.Json.Formatting.None
            });
            byte[] messageSent = Encoding.ASCII.GetBytes(request);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);
            string recvmsg = ParseJsonFromResponse(messageReceived,byteRecv);
            if (JsonConvert.DeserializeObject<Response>(recvmsg).response == ServerCodes.SignOutSucess)
            {
                return true;
            }
            return false;

        }

        public Dictionary<bool, string> CreateRoomRequest(string Information)
        {
            byte[] messageSent = Encoding.ASCII.GetBytes(Information);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);
            string responseCode = ParseJsonFromResponse(messageReceived, byteRecv);
            Dictionary<bool, string> ret = new Dictionary<bool, string>();
            string resp = JsonConvert.DeserializeObject<Response>(responseCode).response;
            ret.Add(resp.Equals(ServerCodes.CreateRoomSuccess), resp);
            return ret;
        }

        public string GetRoomStateRequest(string Information)
        {
            byte[] messageSent = Encoding.ASCII.GetBytes(Information);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);
            string recvmsg = Encoding.UTF8.GetString(messageReceived);
            return recvmsg;
        }

        public string LeaveRoomRequest(string Information)
        {
            byte[] messageSent = Encoding.ASCII.GetBytes(Information);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);

            string rawResponse = Encoding.UTF8.GetString(messageReceived, 0, byteRecv);

            int jsonStartIndex = rawResponse.IndexOf('{');
            if (jsonStartIndex < 0)
                throw new Exception("No JSON object found in server response.");

            string jsonString = rawResponse.Substring(jsonStartIndex);

            Console.WriteLine(jsonString);

            LeaveRoomResponse response = JsonConvert.DeserializeObject<LeaveRoomResponse>(jsonString);
            Console.WriteLine(response.ToString());
            return response.leave_room;

        }

        public string GetRoomsRequest(string Information)
        {
            byte[] messageSent = Encoding.ASCII.GetBytes(Information);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);
            string recvmsg = Encoding.UTF8.GetString(messageReceived);
            return recvmsg;
        }

        public string JoinRoomRequest(string Information)
        {
            byte[] messageSent = Encoding.ASCII.GetBytes(Information);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);
            string recvmsg = ParseJsonFromResponse(messageReceived, byteRecv);
            Response l = JsonConvert.DeserializeObject<Response>(recvmsg);
            return l.response;
        }

        public string CloseRoomRequest(string Information)
        {
            byte[] messageSent = Encoding.ASCII.GetBytes(Information);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);
            string recvmsg = WaitForGameAdmin.ParseJsonFromResponse(messageReceived, byteRecv);
            CloseRoom l = JsonConvert.DeserializeObject<CloseRoom>(recvmsg);
            return l.status;
        }
        public string StartGameRequest(string Information)
        {
            byte[] messageSent = Encoding.ASCII.GetBytes(Information);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);
            string recvmsg = WaitForGameAdmin.ParseJsonFromResponse(messageReceived, byteRecv);
            StartGame l = JsonConvert.DeserializeObject<StartGame>(recvmsg); 
            return l.status;
        }
        public string GetGameResults(string Information)
        {
            byte[] messageSent = Encoding.ASCII.GetBytes(Information);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);
            string recvmsg = ParseJsonFromResponse(messageReceived, byteRecv);
            return recvmsg;
        }
        public string SubmitAnswerRequest(string Information)
        {
            byte[] messageSent = Encoding.ASCII.GetBytes(Information);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);
            string recvmsg = ParseJsonFromResponse(messageReceived, byteRecv);
            return recvmsg;
        }
        public string BackToMenuRequest(string Information)
        {
            byte[] messageSent = Encoding.ASCII.GetBytes(Information);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);
            string recvmsg = ParseJsonFromResponse(messageReceived, byteRecv);
            Response l = JsonConvert.DeserializeObject<Response>(recvmsg);
            return l.response;
        }
        public string GetHighScores(string Information)
        {
            byte[] messageSent = Encoding.ASCII.GetBytes(Information);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);
            string recvmsg = ParseJsonFromResponse(messageReceived, byteRecv);
            return recvmsg;
        }
        public string GetUserStats(string Information)
        {
            byte[] messageSent = Encoding.ASCII.GetBytes(Information);
            int byteSent = sender.Send(messageSent);
            byte[] messageReceived = new byte[1024];
            int byteRecv = sender.Receive(messageReceived);
            string recvmsg = ParseJsonFromResponse(messageReceived, byteRecv);
            return recvmsg;
        }
        

    }
}
