using System;
using System.Collections.Generic;
using System.Text;
using System.Threading;
using System.Windows;
using System.Windows.Controls;
using Newtonsoft.Json;

namespace Client
{
    public partial class JoinRoom : Window
    {
        private JsonFullRoomData roomsData;
        private User curUser;
        private JsonCreateRoomRequest roomInformation;
        private bool running;
        private string lastClicked;

        public JoinRoom(User user)
        {
            InitializeComponent();
            curUser = new User(user);
            roomInformation = new JsonCreateRoomRequest();
            running = true;
            new Thread(initializeList).Start();
        }

        private void Back_Click(object sender, RoutedEventArgs e)
        {
            running = false;
            Main main = new Main(curUser);
            main.Show();
            Close();
        }

        private void RoomList_SelectionChanged(object sender, SelectionChangedEventArgs e)
        {
            if (RoomList.SelectedIndex < 0 || RoomList.SelectedIndex >= RoomList.Items.Count)
                return;

            string selectedItem = RoomList.Items[RoomList.SelectedIndex].ToString();
            lastClicked = selectedItem;

            int roomId;
            string[] parts = selectedItem.Split(')');
            if (parts.Length == 0 || !int.TryParse(parts[0], out roomId))
            {
                MessageBox.Show("Invalid room selection.");
                return;
            }

            // Prevent further selections while joining
            RoomList.IsEnabled = false;

            JsonJoinRoomRequest joinRoom = new JsonJoinRoomRequest
            {
                type = "join_room",
                room_id = roomId
            };

            string joinRoomResponse = curUser.GetCommunicator().JoinRoomRequest(JsonConvert.SerializeObject(joinRoom, new JsonSerializerSettings
            {
                NullValueHandling = NullValueHandling.Ignore,
                Formatting = Formatting.None
            }));

            if (joinRoomResponse.Equals(ServerCodes.JoinRoomSuccess))
            {
                ParseRoomState(roomId);
                running = false;

                Dispatcher.Invoke(() =>
                {
                    WaitForGameUser wfgu = new WaitForGameUser(curUser, roomInformation);
                    wfgu.Show();
                    Close();
                });
            }
            else
            {
                RoomList.IsEnabled = true;
                MessageBox.Show("Error joining room.");
            }
        }

        private JsonFullRoomData GetRooms()
        {
            JsonGlobalRequest getRooms = new JsonGlobalRequest { type = "get_rooms" };

            string roomInfo = curUser.GetCommunicator().GetRoomsRequest(JsonConvert.SerializeObject(getRooms, new JsonSerializerSettings
            {
                NullValueHandling = NullValueHandling.Ignore,
                Formatting = Formatting.None
            }));

            string jsonOnly = WaitForGameAdmin.ParseJsonFromResponse(Encoding.ASCII.GetBytes(roomInfo), roomInfo.Length);
            roomsData = JsonConvert.DeserializeObject<JsonFullRoomData>(jsonOnly);
            return roomsData;
        }

        private void ParseRoomState(int id)
        {
            if (roomsData?.rooms != null && roomsData.rooms.ContainsKey(id))
            {
                var entry = roomsData.rooms[id];
                roomInformation.answer_timeout = entry.Question_timeout;
                roomInformation.max_users = entry.Max_players;
                roomInformation.question_count = entry.Question_count;
                roomInformation.room_name = entry.Name;
            }
        }

        private void initializeList()
        {
            while (running)
            {
                Dispatcher.Invoke(() =>
                {
                    RoomList.Items.Clear();
                });

                JsonFullRoomData rmData = GetRooms();

                if (rmData?.Response != "invalid" && rmData.rooms != null)
                {
                    foreach (var entry in rmData.rooms)
                    {
                        Dispatcher.Invoke(() =>
                        {
                            RoomList.Items.Add($"{entry.Key}) {entry.Value}");
                        });
                    }
                }

                Thread.Sleep(1000); // You can increase this to 5 minutes if needed
            }
        }
    }
}
