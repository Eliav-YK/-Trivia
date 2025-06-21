using System;
using System.Collections.Generic;
using System.Text;
using System.Windows;
using Newtonsoft.Json;

namespace Client
{
    /// <summary>
    /// Interaction logic for GameScore.xaml
    /// </summary>
    public partial class GameScore : Window
    {
        User currClient;

        public GameScore(string gameResult, User client)
        {
            InitializeComponent();
            currClient = new User(client);
            string parsedResults = ParseGameResults(gameResult);
            Score.Content = parsedResults;
        }

        // Classes to match the JSON structure
        public class GameResultEntry
        {
            public int CorrectAnswersCount { get; set; }
            public string Username { get; set; }
            public int WrongAnswerCount { get; set; }
            public double averageAnswerTime { get; set; }
        }

        public class GameResultsResponse
        {
            public List<GameResultEntry> results { get; set; }
            public int status { get; set; }
        }

        private string FixMalformedGameResult(string rawData)
        {
            if (string.IsNullOrEmpty(rawData))
                return rawData;

            string fixedData = rawData;

            fixedData = fixedData.Replace("\"resuilts\"", "\"results\"");

            int firstResultsIndex = fixedData.IndexOf("\"results\"");
            if (firstResultsIndex != -1)
            {
                int secondResultsIndex = fixedData.IndexOf("\"results\"", firstResultsIndex + 1);
                if (secondResultsIndex != -1)
                {
                    int startRemove = fixedData.IndexOf("[", secondResultsIndex);
                    int endRemove = fixedData.IndexOf("[", secondResultsIndex + 1);

                    fixedData = fixedData.Remove(secondResultsIndex, "\"results\":[".Length);
                }
            }


            return fixedData;
        }

        private string ParseGameResults(string gameResult)
        {
            if (string.IsNullOrEmpty(gameResult))
                return "No results to display.";

            string fixedJson = FixMalformedGameResult(gameResult);

            try
            {
                var parsed = JsonConvert.DeserializeObject<GameResultsResponse>(fixedJson);
                if (parsed == null || parsed.results == null || parsed.results.Count == 0)
                    return "No results found.";

                var sb = new StringBuilder();
                foreach (var r in parsed.results)
                {
                    sb.AppendLine($"Player: {r.Username}");
                    sb.AppendLine($"Correct Answers: {r.CorrectAnswersCount}");
                    sb.AppendLine($"Wrong Answers: {r.WrongAnswerCount}");
                    sb.AppendLine($"Average Answer Time: {r.averageAnswerTime} ms");
                    sb.AppendLine("----------------------------");
                }
                return sb.ToString();
            }
            catch (Exception ex)
            {
                return $"Error parsing results: {ex.Message}\nRaw data: {fixedJson}";
            }
        }




        private void ExitGame_Click(object sender, RoutedEventArgs e)
        {
            JsonGlobalRequest jsonRequest = new JsonGlobalRequest
            {
                type = "back_to_menu"
            };

            string resp = currClient.GetCommunicator().BackToMenuRequest(JsonConvert.SerializeObject(jsonRequest, new JsonSerializerSettings
            {
                NullValueHandling = NullValueHandling.Ignore,
                Formatting = Formatting.None
            }));

            if (resp.Trim().Equals("back_to_menu: success", StringComparison.OrdinalIgnoreCase))
            {
                Main main = new Main(currClient);
                main.Show();
                Close();
            }
            else
            {
                MessageBox.Show("Failed to return to menu.");
            }
        }
    }
}
