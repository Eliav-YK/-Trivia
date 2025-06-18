using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using Newtonsoft.Json;

namespace Client
{
    public partial class TriviaGame : Window
    {
        public System.Diagnostics.Stopwatch watch;
        public string lastClickedAnswer;
        public QuestionAnswerData qa;
        public User currClient;

        private List<(int id, string text)> rawAnswersWithIds = new List<(int id, string text)>();

        // Prevent multiple simultaneous submissions
        private bool isWaitingForServerResponse = false;

        public TriviaGame(User client)
        {
            currClient = new User(client);
            InitializeComponent();
            Console.WriteLine("[DEBUG] TriviaGame constructor called");
            initializeQA();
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

            if (qa == null)
            {
                Console.WriteLine("[DEBUG] Received null QuestionAnswerData");
            }
            else
            {
                Console.WriteLine($"[DEBUG] Received Question: {qa.question}");
                if (qa.answers != null)
                {
                    Console.WriteLine($"[DEBUG] Number of answers received: {qa.answers.Count}");
                    for (int i = 0; i < qa.answers.Count; i++)
                    {
                        var pair = qa.answers[i];
                        Console.WriteLine($"[DEBUG] Answer {i}: ID={pair[0]}, Text={pair[1]}");
                    }
                }
                else
                {
                    Console.WriteLine("[DEBUG] qa.answers is null");
                }
            }

            watch = System.Diagnostics.Stopwatch.StartNew();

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

                Console.WriteLine($"[DEBUG] Sending get_game_results request: {jsonRequestResultsStr}");

                string gameResult = currClient.GetCommunicator().GetGameResults(jsonRequestResultsStr);
                Console.WriteLine($"[DEBUG] Game results received: {gameResult}");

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
        }

        private async void Answer_SelectionChanged(object sender, SelectionChangedEventArgs e)
        {
            Console.WriteLine($"[DEBUG] Answer_SelectionChanged called. SelectedIndex: {Answer.SelectedIndex}");

            // Validate selection index
            if (Answer.SelectedIndex < 0 || Answer.SelectedIndex >= Answer.Items.Count)
            {
                Console.WriteLine("[DEBUG] SelectedIndex out of range or invalid");
                return;
            }

            if (isWaitingForServerResponse)
            {
                Console.WriteLine("[DEBUG] Currently waiting for server response, ignoring input");
                return;
            }

            isWaitingForServerResponse = true;

            try
            {
                lastClickedAnswer = Answer.Items[Answer.SelectedIndex].ToString();
                Console.WriteLine($"[DEBUG] User selected answer: {lastClickedAnswer}");

                // Disable answers while processing
                Answer.IsEnabled = false;

                await Task.Run(() => SubmitAnswer());

                Console.WriteLine("[DEBUG] SubmitAnswer finished, re-initializing QA");
                initializeQA();
            }
            catch (Exception ex)
            {
                Console.WriteLine("[ERROR] Exception in Answer_SelectionChanged: " + ex);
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
            Console.WriteLine($"[DEBUG] SubmitAnswer called, elapsed time: {watch.ElapsedMilliseconds} ms");

            var selected = rawAnswersWithIds.FirstOrDefault(x => x.text == lastClickedAnswer);

            if (selected == default)
            {
                Console.WriteLine("[ERROR] Selected answer not found in rawAnswersWithIds");
                MessageBox.Show("Selected answer not found.");
                return;
            }

            Console.WriteLine($"[DEBUG] Submitting answer ID: {selected.id}, Text: {selected.text}");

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

            Console.WriteLine($"[DEBUG] SubmitAnswer request JSON: {jsonPayload}");

            string resp = currClient.GetCommunicator().SubmitAnswerRequest(jsonPayload);

            Console.WriteLine($"[DEBUG] SubmitAnswer response: {resp}");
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

            Debug.WriteLine("[DEBUG] Sending back_to_menu request: " + requestJson);

            string resp = currClient.GetCommunicator().BackToMenuRequest(requestJson);

            Debug.WriteLine("[DEBUG] Raw response received: [" + resp + "]");

            string cleanedResp = resp.Trim();

            Debug.WriteLine("[DEBUG] Cleaned response: [" + cleanedResp + "]");

            if (cleanedResp.Equals("back_to_menu: success", StringComparison.OrdinalIgnoreCase))
            {
                Debug.WriteLine("[DEBUG] Response matched. Opening Main window...");
                Main main = new Main(currClient);
                main.Show();
                Close();
            }
            else
            {
                Debug.WriteLine("[DEBUG] Response did not match. Staying on GameScore window.");
                MessageBox.Show("Failed to return to menu.");
            }
        }

    }
}
