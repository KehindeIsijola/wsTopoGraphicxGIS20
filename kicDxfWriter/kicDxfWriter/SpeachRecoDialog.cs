using System;
using System.Collections.Generic;
using System.Data;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Speech.Recognition;
using System.Windows.Forms;

namespace kicDxfWriter
{
    public partial class SpeachRecoDialog : Form
    {
        public event EventHandler<SpeechRecoEventArgs> OnSpeechRecoMessage;

        #region locals
        DataGridView dataGridView = null;
        string txtSpeech = "";
        /// <summary>
        /// the engine
        /// </summary>
        SpeechRecognitionEngine speechRecognitionEngine = null;

        /// <summary>
        /// list of predefined commands
        /// </summary>
        List<Word> words = new List<Word>();

        #endregion
        public SpeachRecoDialog(ref DataGridView gridView)
        {
            dataGridView = gridView;

            InitializeComponent();
            try
            {
                // create the engine
                speechRecognitionEngine = CreateSpeechEngine("de-DE");

                // hook to events
                speechRecognitionEngine.AudioLevelUpdated += new EventHandler<AudioLevelUpdatedEventArgs>(Engine_AudioLevelUpdated);
                speechRecognitionEngine.SpeechRecognized += new EventHandler<SpeechRecognizedEventArgs>(Engine_SpeechRecognized);

                // load dictionary
                LoadGrammarAndCommands();

                // use the system's default microphone
                speechRecognitionEngine.SetInputToDefaultAudioDevice();

                // start listening
                speechRecognitionEngine.RecognizeAsync(RecognizeMode.Multiple);
            }
            catch (Exception ex)
            {
                MessageBox.Show(ex.Message, "Voice recognition failed");
            }
        }
        #region internal functions and methods

        /// <summary>
        /// Creates the speech engine.
        /// </summary>
        /// <param name="preferredCulture">The preferred culture.</param>
        /// <returns></returns>
        private SpeechRecognitionEngine CreateSpeechEngine(string preferredCulture)
        {
            foreach (RecognizerInfo config in SpeechRecognitionEngine.InstalledRecognizers())
            {
                if (config.Culture.ToString() == preferredCulture)
                {
                    speechRecognitionEngine = new SpeechRecognitionEngine(config);
                    break;
                }
            }

            // if the desired culture is not found, then load default
            if (speechRecognitionEngine == null)
            {
                MessageBox.Show("The desired culture is not installed on this machine, the speech-engine will continue using "
                    + SpeechRecognitionEngine.InstalledRecognizers()[0].Culture.ToString() + " as the default culture.",
                    "Culture " + preferredCulture + " not found!");
                speechRecognitionEngine = new SpeechRecognitionEngine(SpeechRecognitionEngine.InstalledRecognizers()[0]);
            }

            return speechRecognitionEngine;
        }

        /// <summary>
        /// Loads the grammar and commands.
        /// </summary>
        private void LoadGrammarAndCommands()
        {
            try
            {
                Choices texts = new Choices();
                string[] lines = File.ReadAllLines(Environment.CurrentDirectory + "\\example.txt");
                foreach (string line in lines)
                {
                    // skip commentblocks and empty lines..
                    if (line.StartsWith("--") || line == String.Empty) continue;

                    // split the line
                    var parts = line.Split(new char[] { '|' });

                    // add commandItem to the list for later lookup or execution
                    words.Add(new Word() { Text = parts[0], AttachedText = parts[1], IsShellCommand = Convert.ToInt32(parts[2]) /* (parts[2] == "true") */});

                    // add the text to the known choices of speechengine
                    texts.Add(parts[0]);
                }
                Grammar wordsList = new Grammar(new GrammarBuilder(texts));
                speechRecognitionEngine.LoadGrammar(wordsList);
            }
            catch (Exception ex)
            {
                throw ex;
            }
        }

        /// <summary>
        /// Gets the known command.
        /// </summary>
        /// <param name="command">The order.</param>
        /// <returns></returns>
        private string GetKnownTextOrExecute(string command, ref int type)
        {
            try
            {
                var cmd = words.Where(c => c.Text == command).First();

                if (cmd.IsShellCommand == 1)
                {
                    type = 1;
                    Process proc = new Process();
                    proc.EnableRaisingEvents = false;
                    proc.StartInfo.FileName = cmd.AttachedText;
                    proc.Start();
                    return "you just started : " + cmd.AttachedText;
                }
                else if (cmd.IsShellCommand == 0)
                {
                    type = 0;// word formation
                    return cmd.AttachedText;
                }
                else if (cmd.IsShellCommand == 2)
                {
                    type = 2;// parent commands
                    return cmd.AttachedText;
                }
                else if (cmd.IsShellCommand == 3)
                {
                    type = 3;// internal commands
                    return cmd.AttachedText;
                }
                return "";
            }
            catch (Exception)
            {
                return command;
            }
        }

        #region speechEngine events

        /// <summary>
        /// Handles the SpeechRecognized event of the engine control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.Speech.Recognition.SpeechRecognizedEventArgs"/> instance containing the event data.</param>
        void Engine_SpeechRecognized(object sender, SpeechRecognizedEventArgs e)
        {
            int type = 0;
            string strReco = GetKnownTextOrExecute(e.Result.Text, ref type);

            if(type == 0)// form speech
            {
                if (strReco == "Backspace")
                {
                    int c = txtSpoken.Text.Length-1;
                    txtSpoken.Text = txtSpoken.Text.Remove(c);
                    //txtSpoken.Update();
                }
                else
                {
                    txtSpeech = strReco;
                    txtSpoken.Text += strReco;
                    scvText.Text = txtSpeech;
                }
            }
            else if (type == 3)
            {
                if (strReco == "Exit")
                    Close();
                else if (strReco == "Hide")
                    Visible = false;
                else if (strReco == "Show")
                    Visible = true;
                else if (strReco == "Clear")
                {
                    txtSpeech = GetCurrentText(2);// recognised string
                    txtSpoken.Text += "\r\n";
                    scvText.Text = GetCurrentText(1);// command

                }
            }
            else if (type == 2)
            {
                try
                {

                    if (OnSpeechRecoMessage != null)
                    {
                        SpeechRecoEventArgs myEventArgs = new SpeechRecoEventArgs
                        {
                            TxtCommand = GetKnownTextOrExecute(e.Result.Text, ref type),
                            TxtSpeech = txtSpeech
                        };

                        OnSpeechRecoMessage(sender, myEventArgs);
                    }
                }
                catch/* (Exception ex)*/
                {
                    // Perform proper exception handling
                }

            }
        }
        /// <summary>
        /// Handles the AudioLevelUpdated event of the engine control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.Speech.Recognition.AudioLevelUpdatedEventArgs"/> instance containing the event data.</param>
        void Engine_AudioLevelUpdated(object sender, AudioLevelUpdatedEventArgs e)
        {
            prgLevel.Value = e.AudioLevel;
        }

        #endregion

        string GetCurrentText(int normal = 0)
        {
            string[] tempArray = txtSpoken.Lines;
            int nLines = tempArray.Count<string>();
                if(normal == 0)
                {
                    // last string is current
                    if (nLines >= 1)
                        return tempArray[nLines-1];

                }
                else
                {
                    // last string is current -1 for Command
                    if (nLines >= 2)
                        return tempArray[nLines - 2];

                }
            return "";
        }

        #endregion

        private void SpeachRecoDialog_FormClosing(object sender, FormClosingEventArgs e)
        {
            // unhook events
            speechRecognitionEngine.RecognizeAsyncStop();
            // clean references
            speechRecognitionEngine.Dispose();

        }

        private void BtnClose_Click(object sender, EventArgs e)
        {
            this.Close();
        }
    }
    public class Word
	{
        public Word() { }
        public string Text { get; set; }
        public string AttachedText { get; set; }
        public int IsShellCommand { get; set; }
	}

    public class SpeechRecoEventArgs : EventArgs
    {
        public string TxtCommand
        {
            get;
            set;
        }
        public string TxtSpeech
        {
            get;
            set;
        }


    }
}
