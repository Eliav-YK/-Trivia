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
            // Remove first 2 characters (e.g. "A◄")
            if (highScores.Length > 2)
                highScores = highScores.Substring(2);

            try
            {
                JObject obj = JObject.Parse(highScores);
                JArray scoresArray = (JArray)obj["HighScores"];

                if (scoresArray == null || scoresArray.Count == 0)
                {
                    return "No best players";
                }

                // Join all scores into a multiline string
                StringBuilder sb = new StringBuilder();
                foreach (var score in scoresArray)
                {
                    sb.AppendLine(score.ToString());
                }

                return sb.ToString().TrimEnd();
            }
            catch (Exception e)
            {
                return "There are no players dear!";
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
