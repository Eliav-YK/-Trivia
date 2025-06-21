using Newtonsoft.Json.Linq;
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

namespace Client
{
    /// <summary>
    /// Interaction logic for BestScores.xaml
    /// </summary>
    public partial class BestScores : Window
    {
        User currentClient;
        public BestScores(User client)
        {
            currentClient = new User(client);
            InitializeComponent();
            InitializeHighScore();
        }

        public void InitializeHighScore()
        {
            JsonGlobalRequest jsonRequest = new JsonGlobalRequest
            {
                type = "get_highscores"
            };

            string highScores = currentClient.GetCommunicator().GetHighScores(Newtonsoft.Json.JsonConvert.SerializeObject(jsonRequest, new Newtonsoft.Json.JsonSerializerSettings
            {
                NullValueHandling = Newtonsoft.Json.NullValueHandling.Ignore,
                Formatting = Newtonsoft.Json.Formatting.None
            }));

            Score.Content = parse(highScores);
        }

        private string parse(string highScores)
        {
            if (highScores.Length > 2)
                highScores = highScores.Substring(2);

            try
            {
                JObject obj = JObject.Parse(highScores);

                if (obj["HighScores"] is JArray scoresArray && scoresArray.Count > 0)
                {
                    return string.Join(Environment.NewLine, scoresArray.Select(s => s.ToString()));
                }
                else
                {
                    return "No best players";
                }
            }
            catch
            {
                return highScores; 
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
