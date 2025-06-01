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
            public string response { get; set; }
            public List<string> players { get; set; }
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
            // Existing logic if any
        }

        private void initializeList()
        {
            Dictionary<string, string> playerDict = GetRoomInfo();
            while (running)
            {
                // Clear list on UI thread
                this.Dispatcher.Invoke(() =>
                {
                    participantList.Items.Clear();
                });

                // Add players on UI thread
                foreach (KeyValuePair<string, string> entry in playerDict)
                {
                    this.Dispatcher.Invoke(() =>
                    {
                        participantList.Items.Add(entry.Value);
                    });
                }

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

            // Strip the header bytes (adjust headerLength if needed, admin uses 5)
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

            if (response?.response == "get_room_state: success" && response.players != null)
            {
                return response.players.ToDictionary(x => x, x => x);
            }

            // Handle errors like game started or room shutdown if needed here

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

            if (leaveResponse.Equals("leave_room: success"))
            {
                running = false;
                Main main = new Main(curUser);
                main.Show();
                Close();
            }
        }

        public static string ParseJsonFromResponse(byte[] buffer, int length)
        {
            int headerLength = 5; // Adjust this if your server uses different prefix size
            if (length < headerLength) return "{}";
            return Encoding.UTF8.GetString(buffer, headerLength, length - headerLength);
        }
    }
}
