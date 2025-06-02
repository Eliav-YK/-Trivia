using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Shapes;

namespace Client
{
    /// <summary>
    /// Interaction logic for Status.xaml
    /// </summary>
    public partial class Status : Window
    {
        User currentClient;

        public Status(User client)
        {
            currentClient = new User(client);
            InitializeComponent();
            InitializeStats();
        }

        private void InitializeStats()
        {
            JsonGlobalRequest jsonRequest = new JsonGlobalRequest
            {
                type = "get_user_stats"
            };

            string stats = currentClient.GetCommunicator().GetUserStats(
                Newtonsoft.Json.JsonConvert.SerializeObject(jsonRequest));

            Console.WriteLine("RAW STATS:\n" + stats);

            if (!stats.TrimStart().StartsWith("{"))
            {
                stats = "{\"" + stats;
            }

            Stats.Content = ParseJsonStats(stats);
        }


        private string ParseJsonStats(string json)
        {
            try
            {
                var dict = Newtonsoft.Json.JsonConvert.DeserializeObject<Dictionary<string, string>>(json);
                StringBuilder sb = new StringBuilder();

                foreach (var kvp in dict)
                {
                    sb.AppendLine($"{kvp.Key}: {kvp.Value}");
                }

                return sb.ToString();
            }
            catch (Exception ex)
            {
                return "Error parsing stats: " + ex.Message;
            }
        }



        private void Back_Click(object sender, RoutedEventArgs e)
        {
            Main main = new Main(currentClient);
            main.Show();
            Close();
        }
    }
}
