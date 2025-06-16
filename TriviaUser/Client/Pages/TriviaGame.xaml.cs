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
    public partial class TriviaGame : Window
    {
        public System.Diagnostics.Stopwatch watch;
        public string lastClickedAnswer;
        public QuestionAnswerData qa;
        public User currClient;

        // Store answers with their IDs for correct answer_id submission
        private List<(int id, string text)> rawAnswersWithIds = new List<(int id, string text)>();

        public TriviaGame(User client)
        {
            currClient = new User(client);
            InitializeComponent();
            initializeQA();
        }

        public void initializeQA()
        {
            JsonGlobalRequest request = new JsonGlobalRequest
            {
                type = "get_question"
            };

            // Serialize request to JSON string
            string jsonRequest = JsonConvert.SerializeObject(request, new JsonSerializerSettings
            {
                NullValueHandling = NullValueHandling.Ignore,
                Formatting = Formatting.None
            });

            // Call communicator which returns QuestionAnswerData object (not string)
            qa = currClient.GetCommunicator().GetQuestionAnswer(jsonRequest);

            watch = System.Diagnostics.Stopwatch.StartNew();

            if (qa == null || string.IsNullOrEmpty(qa.question))
            {
                // No question means game ended, get results
                JsonGlobalRequest jsonRequestResults = new JsonGlobalRequest
                {
                    type = "get_game_results"
                };

                string jsonRequestResultsStr = JsonConvert.SerializeObject(jsonRequestResults, new JsonSerializerSettings
                {
                    NullValueHandling = NullValueHandling.Ignore,
                    Formatting = Formatting.None
                });

                string gameResult = currClient.GetCommunicator().GetGameResults(jsonRequestResultsStr);
                GameScore gs = new GameScore(gameResult, currClient);
                gs.Show();
                Close();
                return;
            }

            Answer.Items.Clear();
            rawAnswersWithIds.Clear();
            QuestionBox.Text = qa.question;
            foreach (var pair in qa.answers)
            {
                int id = Convert.ToInt32(pair[0]);
                string text = pair[1].ToString();
                rawAnswersWithIds.Add((id, text));
                Answer.Items.Add(text);
            }
        }



        private void Answer_SelectionChanged(object sender, SelectionChangedEventArgs e)
        {
            try
            {
                lastClickedAnswer = Answer.Items[Answer.SelectedIndex].ToString();
                SubmitAnswer();
                initializeQA();
            }
            catch
            {
                // Optionally log or handle exceptions
            }
        }

        public void SubmitAnswer()
        {
            watch.Stop();

            // Find answer_id for the clicked answer text
            var selected = rawAnswersWithIds.FirstOrDefault(x => x.text == lastClickedAnswer);

            if (selected == default)
            {
                MessageBox.Show("Selected answer not found.");
                return;
            }

            JsonSubmitAnswerRequest jsonRequest = new JsonSubmitAnswerRequest
            {
                type = "submit_answer",
                answer_id = selected.id,
                time_to_answer = watch.ElapsedMilliseconds
            };

            string resp = currClient.GetCommunicator().SubmitAnswerRequest(
                JsonConvert.SerializeObject(jsonRequest, new JsonSerializerSettings
                {
                    NullValueHandling = NullValueHandling.Ignore,
                    Formatting = Formatting.None
                }));
        }

        private void ExitGame_Click(object sender, RoutedEventArgs e)
        {
            JsonGlobalRequest jsonRequest = new JsonGlobalRequest
            {
                type = "leave_room"
            };

            string resp = currClient.GetCommunicator().BackToMenuRequest(
                JsonConvert.SerializeObject(jsonRequest, new JsonSerializerSettings
                {
                    NullValueHandling = NullValueHandling.Ignore,
                    Formatting = Formatting.None
                }));

            if (resp.Equals("success"))
            {
                Main m = new Main(currClient);
                m.Show();
                Close();
            }
        }
    }
}
