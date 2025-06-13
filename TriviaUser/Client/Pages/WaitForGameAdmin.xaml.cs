using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Shapes;
using Newtonsoft.Json;

namespace Client
{
    /// <summary>
    /// Interaction logic for WaitForGame.xaml
    /// </summary>
    /// 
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

                this.Dispatcher.Invoke(new Action(() =>
                {
                    participantList.Items.Clear();
                }));
                foreach (KeyValuePair<string, string> entry in PlayerDict)
                {
                    this.Dispatcher.Invoke(new Action(() =>
                    {
                        participantList.Items.Add(entry.Value);
                    }));

                }
                System.Threading.Thread.Sleep(1000);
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
            string response = CurrentClient.GetCommunicator().CloseRoomRequest(Newtonsoft.Json.JsonConvert.SerializeObject(closeRoom, new Newtonsoft.Json.JsonSerializerSettings
            {
                NullValueHandling = Newtonsoft.Json.NullValueHandling.Ignore,
                Formatting = Newtonsoft.Json.Formatting.None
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
            string response = CurrentClient.GetCommunicator().StartGameRequest(Newtonsoft.Json.JsonConvert.SerializeObject(request, new Newtonsoft.Json.JsonSerializerSettings
            {
                NullValueHandling = Newtonsoft.Json.NullValueHandling.Ignore,
                Formatting = Newtonsoft.Json.Formatting.None
            }));

            if (response.Equals("start_game: success"))
            {
                running = false;
                TriviaGame m = new TriviaGame(CurrentClient);
                m.Show();
                Close();
            }
        }
    }
}
