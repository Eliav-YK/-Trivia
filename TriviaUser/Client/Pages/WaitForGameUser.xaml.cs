using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading;
using System.Windows;
using System.Windows.Controls;
using Newtonsoft.Json;

namespace Client
{
    /// <summary>
    /// Interaction logic for WaitForGameUser.xaml
    /// </summary>
    public partial class WaitForGameUser : Window
    {
        User curUser;
        bool running;
        JsonCreateRoomRequest currRoomState;

        // Strongly typed class for JSON deserialization
        public class GetRoomStateResponse
        {
            public int AnswerCount { get; set; }
            public int answerTimeOut { get; set; }
            public bool hasGameBegun { get; set; }
            public List<string> players { get; set; }
            public int status { get; set; }
        }


        public WaitForGameUser(User user, JsonCreateRoomRequest roomInfo)
        {
            currRoomState = new JsonCreateRoomRequest(roomInfo);
            curUser = new User(user);
            InitializeComponent();
            running = true;
            new Thread(initializeList).Start();
            Information.Text = roomInfo.ToString();
            RoomName.Content += roomInfo.room_name;
        }

        private void ParticipantList_SelectionChanged(object sender, SelectionChangedEventArgs e)
        {
        }

        private void initializeList()
        {
            Dictionary<string, string> playerDict = GetRoomInfo();
            while (running)
            {
                if (playerDict.Count == 0)
                {
                    running = false;
                    this.Dispatcher.Invoke(() =>
                    {
                        MessageBox.Show("Room closed!");
                        Main main = new Main(curUser);
                        main.Show();
                        Close();
                    });
                    return;
                }

                this.Dispatcher.Invoke(() =>
                {
                    participantList.Items.Clear();
                    foreach (KeyValuePair<string, string> entry in playerDict)
                    {
                        participantList.Items.Add(entry.Value);
                    }
                });

                Thread.Sleep(1000);
                if (running) playerDict = GetRoomInfo();
            }
        }

        private Dictionary<string, string> GetRoomInfo()
        {
            JsonGlobalRequest jsonRequest = new JsonGlobalRequest
            {
                type = "get_room_state"
            };

            string rawResponse = curUser.GetCommunicator().GetRoomStateRequest(
                JsonConvert.SerializeObject(jsonRequest, new JsonSerializerSettings
                {
                    NullValueHandling = NullValueHandling.Ignore,
                    Formatting = Formatting.None
                }));

            // Strip the header bytes (adjust headerLength if needed)
            string jsonOnly = ParseJsonFromResponse(Encoding.ASCII.GetBytes(rawResponse), rawResponse.Length);

            GetRoomStateResponse response = null;
            try
            {
                response = JsonConvert.DeserializeObject<GetRoomStateResponse>(jsonOnly);
            }
            catch (Exception ex)
            {
                Console.WriteLine("JSON deserialization error: " + ex.Message);
                Console.WriteLine("Raw JSON received from server:");
                Console.WriteLine(jsonOnly);
                return new Dictionary<string, string>();
            }
            
            if (response?.status == 1 && response.players != null)
            {
                if(response.hasGameBegun)
                {
                    running = false;
                    this.Dispatcher.Invoke(() =>
                    {
                        TriviaGame m = new TriviaGame(curUser);
                        m.Show();
                        this.Close();
                    });
                }
                return response.players.ToDictionary(x => x, x => x);
            }

            return new Dictionary<string, string>();
        }

        private void LeaveRoom_Click(object sender, RoutedEventArgs e)
        {
            JsonGlobalRequest jsonRequest = new JsonGlobalRequest
            {
                type = "leave_room"
            };

            string leaveResponse = curUser.GetCommunicator().LeaveRoomRequest(
                JsonConvert.SerializeObject(jsonRequest, new JsonSerializerSettings
                {
                    NullValueHandling = NullValueHandling.Ignore,
                    Formatting = Formatting.None
                }));

            if (leaveResponse.Equals("success"))
            {
                running = false;
                Main main = new Main(curUser);
                main.Show();
                Close();
            }
        }

        public static string ParseJsonFromResponse(byte[] buffer, int length)
        {
            int headerLength = 5;
            if (length < headerLength) return "{}";
            return Encoding.UTF8.GetString(buffer, headerLength, length - headerLength);
        }
    }
}
