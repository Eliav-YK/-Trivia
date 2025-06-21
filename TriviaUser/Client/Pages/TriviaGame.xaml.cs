using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Threading.Tasks;
using System.Timers;
using System.Windows;
using System.Windows.Controls;
using Newtonsoft.Json;
using System.Windows.Threading;

namespace Client
{
    public partial class TriviaGame : Window
    {
        public Stopwatch watch;
        public string lastClickedAnswer;
        public QuestionAnswerData qa;
        public User currClient;

        private List<(int id, string text)> rawAnswersWithIds = new List<(int id, string text)>();
        private bool isWaitingForServerResponse = false;
        private int answerTimeout;
        private Timer autoAnswerTimer;

        public TriviaGame(User user, int timeout)
        {
            InitializeComponent();
            currClient = new User(user);
            answerTimeout = timeout;
            LoadNextQuestion();
        }

        public void initializeQA()
        {
            Console.WriteLine("[DEBUG] initializeQA called");

            JsonGlobalRequest request = new JsonGlobalRequest
            {
                type = "get_question"
            };

            string jsonRequest = JsonConvert.SerializeObject(request, new JsonSerializerSettings
            {
                NullValueHandling = NullValueHandling.Ignore,
                Formatting = Formatting.None
            });

            Console.WriteLine($"[DEBUG] Sending get_question request: {jsonRequest}");

            qa = currClient.GetCommunicator().GetQuestionAnswer(jsonRequest);

            watch = Stopwatch.StartNew();

            if (qa == null || string.IsNullOrEmpty(qa.question))
            {
                Console.WriteLine("[DEBUG] No question received or empty question. Fetching game results...");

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

            Answer.IsEnabled = true;
            Console.WriteLine("[DEBUG] Question and answers populated in UI");
            StartQuestionTimer(answerTimeout);
            StartAutoAnswerTimer(); 
        }

        private async void Answer_SelectionChanged(object sender, SelectionChangedEventArgs e)
        {
            if (Answer.SelectedIndex < 0 || Answer.SelectedIndex >= Answer.Items.Count) return;
            if (isWaitingForServerResponse) return;

            autoAnswerTimer?.Stop(); 

            isWaitingForServerResponse = true;

            try
            {
                lastClickedAnswer = Answer.Items[Answer.SelectedIndex].ToString();
                Answer.IsEnabled = false;

                await Task.Run(() => SubmitAnswer());

                initializeQA();
            }
            catch (Exception ex)
            {
                MessageBox.Show("An error occurred: " + ex.Message);
            }
            finally
            {
                isWaitingForServerResponse = false;
                Answer.IsEnabled = true;
            }
        }

        public void SubmitAnswer()
        {
            watch.Stop();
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

            string jsonPayload = JsonConvert.SerializeObject(jsonRequest, new JsonSerializerSettings
            {
                NullValueHandling = NullValueHandling.Ignore,
                Formatting = Formatting.None
            });

            string resp = currClient.GetCommunicator().SubmitAnswerRequest(jsonPayload);
            Console.WriteLine($"[DEBUG] SubmitAnswer response: {resp}");
        }

        private void StartAutoAnswerTimer()
        {
            autoAnswerTimer?.Stop();

            autoAnswerTimer = new Timer(answerTimeout * 1000);
            autoAnswerTimer.Elapsed += (s, e) =>
            {
                autoAnswerTimer.Stop();
                Dispatcher.Invoke(() =>
                {
                    if (!isWaitingForServerResponse && Answer.Items.Count > 0)
                    {
                        Console.WriteLine("[DEBUG] Auto-answer timer expired. Selecting default answer.");
                        Answer.SelectedIndex = 0; 
                    }
                });
            };
            autoAnswerTimer.AutoReset = false;
            autoAnswerTimer.Start();
        }

        private void ExitGame_Click(object sender, RoutedEventArgs e)
        {
            JsonGlobalRequest jsonRequest = new JsonGlobalRequest
            {
                type = "back_to_menu"
            };

            string requestJson = JsonConvert.SerializeObject(jsonRequest, new JsonSerializerSettings
            {
                NullValueHandling = NullValueHandling.Ignore,
                Formatting = Formatting.None
            });

            string resp = currClient.GetCommunicator().BackToMenuRequest(requestJson);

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
        private DispatcherTimer _questionTimer;
        private int _timeLeftInSeconds;

        private void StartQuestionTimer(int seconds)
        {
            // Stop and detach previous timer if exists
            if (_questionTimer != null)
            {
                _questionTimer.Stop();
                _questionTimer.Tick -= QuestionTimer_Tick;
            }

            _timeLeftInSeconds = seconds;
            QuestionTimerLabel.Content = $"Time: {_timeLeftInSeconds}";

            _questionTimer = new DispatcherTimer();
            _questionTimer.Interval = TimeSpan.FromSeconds(1);
            _questionTimer.Tick += QuestionTimer_Tick;
            _questionTimer.Start();
        }


        private void QuestionTimer_Tick(object sender, EventArgs e)
        {
            _timeLeftInSeconds--;
            QuestionTimerLabel.Content = $"Time: {_timeLeftInSeconds}";
        }
        private void LoadNextQuestion()
        {
            initializeQA();
        }
    }
}
