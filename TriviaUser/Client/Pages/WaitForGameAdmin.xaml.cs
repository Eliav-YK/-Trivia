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
    public class GetRoomStateResponse
    {
        public int AnswerCount { get; set; }
        public int answerTimeOut { get; set; }
        public bool hasGameBegun { get; set; }
        public List<string> players { get; set; }
        public int status { get; set; }
    }

    public partial class WaitForGameAdmin : Window
    {
        private User CurrentClient;
        private JsonCreateRoomRequest roomInformation;
        private bool running;

        public WaitForGameAdmin(User client, JsonCreateRoomRequest CurrentRoomInfo)
        {
            CurrentClient = new User(client);
            roomInformation = new JsonCreateRoomRequest(CurrentRoomInfo);
            InitializeComponent();
            running = true;
            new Thread(initializeList).Start();
            information.Text = roomInformation.ToString();
            RoomName.Content += roomInformation.room_name;
        }

        private void initializeList()
        {
            Dictionary<string, string> PlayerDict = GetRoomInfo();
            while (running)
            {
                this.Dispatcher.Invoke(() =>
                {
                    participantList.Items.Clear();
                });

                foreach (KeyValuePair<string, string> entry in PlayerDict)
                {
                    this.Dispatcher.Invoke(() =>
                    {
                        participantList.Items.Add(entry.Value);
                    });
                }

                Thread.Sleep(1000);
                if (running) PlayerDict = GetRoomInfo();
            }
        }

        public static string ParseJsonFromResponse(byte[] buffer, int length)
        {
            if (length < 5) return "{}";
            return Encoding.UTF8.GetString(buffer, 5, length - 5);
        }

        private void ParticipantList_SelectionChanged(object sender, SelectionChangedEventArgs e)
        {
        }

        private Dictionary<string, string> GetRoomInfo()
        {
            JsonGlobalRequest jsonRequest = new JsonGlobalRequest
            {
                type = "get_room_state"
            };

            string responseJson = CurrentClient.GetCommunicator().GetRoomStateRequest(
                JsonConvert.SerializeObject(jsonRequest, new JsonSerializerSettings
                {
                    NullValueHandling = NullValueHandling.Ignore,
                    Formatting = Formatting.None
                }));

            string jsonOnly = ParseJsonFromResponse(Encoding.ASCII.GetBytes(responseJson), responseJson.Length);

            GetRoomStateResponse response = JsonConvert.DeserializeObject<GetRoomStateResponse>(jsonOnly);

            if (response.status == 1)
                return response.players.ToDictionary(x => x, x => x);
            else
                return new Dictionary<string, string>();
        }

        private void Button_Click(object sender, RoutedEventArgs e)
        {
            new Thread(initializeList).Start();
        }

        private void CloseGame_Click(object sender, RoutedEventArgs e)
        {
            JsonGlobalRequest closeRoom = new JsonGlobalRequest
            {
                type = "close_room"
            };

            string response = CurrentClient.GetCommunicator().CloseRoomRequest(
                JsonConvert.SerializeObject(closeRoom, new JsonSerializerSettings
                {
                    NullValueHandling = NullValueHandling.Ignore,
                    Formatting = Formatting.None
                }));

            if (response.Equals("close_room: success"))
            {
                running = false;
                Main m = new Main(CurrentClient);
                m.Show();
                Close();
            }
        }

        private void StartGame_Click(object sender, RoutedEventArgs e)
        {
            JsonGlobalRequest request = new JsonGlobalRequest()
            {
                type = "start_game"
            };

            string response = CurrentClient.GetCommunicator().StartGameRequest(
                JsonConvert.SerializeObject(request, new JsonSerializerSettings
                {
                    NullValueHandling = NullValueHandling.Ignore,
                    Formatting = Formatting.None
                }));

            if (response.Equals("start_game: success"))
            {
                running = false;
                TriviaGame m = new TriviaGame(CurrentClient, roomInformation.answer_timeout);
                m.Show();
                Close();
            }
        }
    }
}
