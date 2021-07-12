using System;
using System.Runtime.InteropServices;
using System.Speech.Recognition;
using GuidAttribute = System.Runtime.InteropServices.GuidAttribute;
using System.Collections.Generic;
using System.Data;
using System.Linq;
using System.Windows.Forms;
using System.Diagnostics;
using System.Speech.Synthesis;

namespace SpeechRecognizer
{
    [ComVisible(true)]
    [Guid("A1D169D2-33A7-4596-8CAD-11CF2268ADA3")]
    public interface ISpeechRecoEventArgs 
        {
        [DispId(6)]
        string TxtCommand
        {
            get;
            set;
        }
        [DispId(7)]
        string TxtSpeech
        {
            get;
            set;
        }

    }

    [Guid("B865B945-6569-424A-B376-6ABFEF1DCB66")]
    [ClassInterface(ClassInterfaceType.None)]
    [ComVisible(true)]
    [ProgId("SpeechRecoEvent.Event")]
    public class SpeechRecoEventArgs : EventArgs, ISpeechRecoEventArgs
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

    [Guid("D3CE54A2-9C8D-4EA0-AB31-2A97970F469A")]
    [ComVisible(true)]
    public interface ISpeechReco
    {
        [DispId(1)]
        void StartSpeech();

        [DispId(2)]
        void LoadGrammar(string[] grammar);

        [DispId(3)]
        string TxtSpoken { get; }

        [DispId(4)]
        object TxtReceptacle { get; set; }


        [DispId(5)]
        void OnSpeechRecoMessage(object sender, SpeechRecoEventArgs myEventArgs);

    }

    [Guid("A7A5C4C9-F4DA-4CD3-8D01-F7F42512ED04")]
    [ClassInterface(ClassInterfaceType.None)]
    [ComVisible(true)]
    [ProgId("SpeechRecoLib.Test")]
    public class SpeechReco : ISpeechReco
    {
        SpeechRecognitionEngine speechRecognizer = null;
        //SpeechRecognizer speechRecognizer = null;
        List<Word> words = new List<Word>();
        private bool SpeechToCell = true;
        #region SpeechLines
        private string[] SpeechTexts = { "-- format",
"-- [text to recognize] | [text to display or execute] | [is text a command?]",
"-- simple text --",
"zero|0|0",
"one|1|0",
"two|2|0",
"three|3|0",
"number three|3|0",
"four|4|0",
"five|5|0",
"six|6|0",
"seven|7|0",
"eight|8|0",
"nine|9|0",
"ten|10|0",
"Degrees|°|0",
"Minutes|'|0",
"Seconds|\"|0",
"Point|.|0",
"Dot|.|0",
"Backspace|Backspace|0",
"First Row Select|FirstSelect|0",
"Second Row Select|SecondSelect|0",
"Select|Select|0",
"Space| |0",
"Enter|\r|0",
"Minus|-|0",
"Plus|+|0",
"Divide|\\|0",
"Times|*|0",
"A|a|0",
"B|b|0",
"C|c|0",
"D|d|0",
"E|e|0",
"G|g|0",
"H|h|0",
"I|i|0",
"J|j|0",
"K|k|0",
"L|l|0",
"M|m|0",
"N|n|0",
"O|o|0",
"p|p|0",
"Q|q|0",
"R|r|0",
"S|s|0",
"T|t|0",
"U|u|0",
"V|v|0",
"W|w|0",
"X|x|0",
"Y|y|0",
"Z|z|0",
"Cap A|A|0",
"Cap B|B|0",
"Cap C|C|0",
"Cap D|D|0",
"Cap E|E|0",
"Cap F|F|0",
"Cap G|G|0",
"Cap H|H|0",
"Cap I|I|0",
"Cap J|J|0",
"Cap K|K|0",
"Cap L|L|0",
"Cap M|M|0",
"Cap N|N|0",
"Cap O|O|0",
"Cap P|P|0",
"Cap Q|Q|0",
"Cap R|R|0",
"Cap S|S|0",
"Cap T|T|0",
"Cap U|U|0",
"Cap V|V|0",
"Cap W|W|0",
"Cap X|X|0",
"Cap Y|Y|0",
"Cap Z|Z|0",
"-- Parent Commands --",
"Column Left|ColumnLeft|2",
"Column Right|ColumnRight|2",
"Column zero|Column0|2",
"Column one|Column1|2",
"Column two|Column2|2",
"Column three|Column3|2",
"Column four|Column4|2",
"Column five|Column5|2",
"Column six|Column6|2",
"Column seven|Column7|2",
"Column eight|Column8|2",
"Point ID|Column0|2",
"Bearing|Column1|2",
"Northing|Column3|2",
"Easting|Column4|2",
"Height|Column5|2",
"Notes And Comments|Column6|2",
"Tag Comments|Column7|2",
"TitleCol|Column8|2",
"Row Up|RowUp|2",
"Row Down|Row Down|2",
"Row Minus|DelRow|2",
"Row Plus|AddRow|2",
"Insert Row|AddRow|2",
"Delete Row|DelRow|2",
"Update Cell|Update|2",
"File Save|FileSafe|2",
"File Read|FileRead|2",
"App Exit|AppExit|2",
"Compute Area|ComputeArea|2",
"Compute XY|ComputeXY|2",
"Compute Bearing|ComputeBearing|2",
"Create CAD|CreateDXF|2",
"Provisional Stamp|Stamp|2",
"Show Area Within Plots|AreaWithinPlots|2",
"Show Area List|AreaList|2",
"Verge Plots|VergePlots|2",
"Record Copy|RecordCopy|2",
"Image Stamp|ImageStamp|2",
"Customize Paper|CustomizePaper|2",
"Blue Paper|BluePaper|2",
"Annotate Lots|AnnotateLots|2",
"Show Row Numbers|RowNumbers|2",
"Edit Notes|EditNotes|2",
"Repeat Header|RepeatHeader|2",
"Exit App|AppExit|2",
"Adjust|Adjust|2",
"Block Notation Roman|BlockRoman|2",
"Block Notation Letter|BlockLetter|2",
"Block Notation Arabic|BlockArabic|2",
"Plot Notation Roman|PlotRoman|2",
"Plot Notation Letter|PlotLetter|2",
"Plot Notation Arabic|PlotArabic|2",
"Help About|HelpAbout|2",
"-- App Commands --",
"wordpad|wordpad.exe|1",
"calculator|calc.exe|1",
"autocad|acad.exe|1",
"Command|Clear|3",
"Exit Thread|Exit|3",
"Cell|WriteCell|3",
"Text|WriteText|3"
                };
        #endregion
        SpeechForm speech = new SpeechForm();
        //public delegate void OnSpeechRecoMessageDelegate();

        public string TxtSpoken { get; }
        public object TxtReceptacle { get; set; }
        public void OnSpeechRecoMessage(object sender, SpeechRecoEventArgs myEventArgs) { }

        public void StartSpeech()
        {
            if(!speech.Visible)
                speech.Show();

            try
            {
                // create the engine
                speechRecognizer = CreateSpeechEngine("de-DE");

                // hook to events
                speechRecognizer.AudioLevelUpdated += new EventHandler<AudioLevelUpdatedEventArgs>(Engine_AudioLevelUpdated);
                speechRecognizer.SpeechRecognized += new EventHandler<SpeechRecognizedEventArgs>(Engine_SpeechRecognized);
                speechRecognizer.SpeechRecognitionRejected += new EventHandler<SpeechRecognitionRejectedEventArgs>(Engine_SpeechRecognitionRejected);
                speechRecognizer.RecognizeCompleted += new EventHandler<RecognizeCompletedEventArgs>(Engine_RecognizeCompletedHandler);

                // load dictionary
                LoadGrammarAndCommands();

                // use the system's default microphone
                speechRecognizer.SetInputToDefaultAudioDevice();

                // start listening
                speechRecognizer.RecognizeAsync(RecognizeMode.Multiple);
                SpeechSynthesizer synthesizer = new SpeechSynthesizer();
                synthesizer.Speak("Start Your Commands or Compose text with numbers or letters");
               // OnSpeechRecoMessage += FaR_OnSpeechRecoMessageSent;
            }
            catch (Exception ex)
            {
                MessageBox.Show(ex.Message, "Voice recognition failed");
            }

            throw new NotImplementedException();
        }

        /// <summary>
        /// Creates the speech engine.
        /// </summary>
        /// <param name="preferredCulture">The preferred culture.</param>
        /// <returns></returns>
        private SpeechRecognitionEngine CreateSpeechEngine(string preferredCulture)
        {
            /*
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
            }*/

            speechRecognizer = new SpeechRecognitionEngine(SpeechRecognitionEngine.InstalledRecognizers()[0]);

            return speechRecognizer;
        }

        /// <summary>
        /// Loads the grammar and commands.
        /// </summary>
        private void LoadGrammarAndCommands()
        {
            try
            {
                Choices texts = new Choices();
                // string[] lines = File.ReadAllLines(Environment.CurrentDirectory + "\\example.txt");
                foreach (string line in SpeechTexts)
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
                speechRecognizer.LoadGrammar(wordsList);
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

        internal enum WordType
        {
            Text,
            Normalized = Text,
            Lexical,
            Pronunciation
        }

        /// <summary>
        /// Handles the SpeechRecognized event of the engine control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.Speech.Recognition.SpeechRecognizedEventArgs"/> instance containing the event data.</param>
        void Engine_SpeechRecognized(object sender, SpeechRecognizedEventArgs e)
        {
            int type = 0;
            string strReco = GetKnownTextOrExecute(e.Result.Text, ref type);


            if (type == 0)// form speech from numbers and letters
            {
                if(SpeechToCell)
                {
                    if (strReco == "Backspace")
                    {
                        if (speech.txtSpeech.Text.Length - 1 >= 0)
                            speech.txtSpeech.Text = speech.txtSpeech.Text.Remove(speech.txtSpeech.Text.Length - 1);

                    }
                    else
                    {
                        speech.txtSpeech.Text += strReco;
                    }

                }
                else
                {
                    if (strReco == "Backspace")
                    {
                        if (TxtReceptacle.ToString().Length - 1 >= 0)
                            TxtReceptacle = TxtReceptacle.ToString().Remove(TxtReceptacle.ToString().Length - 1);

                    }
                    else
                    {
                        TxtReceptacle += strReco;
                    }

                }
            }
            else if (type == 3)// internal commands
            {
                if (strReco.Equals("Exit"))
                {
                    ((SpeechRecognitionEngine)sender).RecognizeAsyncCancel();
                }

                if (strReco.Equals("WriteText"))
                {
                    SpeechToCell = false;
                }
                else if (strReco.Equals("WriteCell"))
                {
                    SpeechToCell = true;

                }
            }

            else if (type == 2)// pass to SpeechRecoMessage
            {
                try
                {

                   // if (OnSpeechRecoMessage != null)
                    {
                        SpeechRecoEventArgs myEventArgs = new SpeechRecoEventArgs
                        {
                            TxtCommand = GetKnownTextOrExecute(e.Result.Text, ref type),
                            TxtSpeech = speech.txtSpeech.Text
                        };

                        OnSpeechRecoMessage(sender, myEventArgs);
                    }
                }
                catch (Exception /*ex*/)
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
            speech.prgLevel.Value = e.AudioLevel;
        }
        // Handle the SpeechRecognitionRejected event.
        static void Engine_SpeechRecognitionRejected(object sender, SpeechRecognitionRejectedEventArgs e)
        {
            string Caption = "Speech input was rejected.";
            string texts = "";
            foreach (RecognizedPhrase phrase in e.Result.Alternates)
            {
                texts += "  Rejected phrase: " + phrase.Text + ":  Confidence score: " + phrase.Confidence + Environment.NewLine;
            }
            MessageBox.Show(texts, Caption, MessageBoxButtons.OK, MessageBoxIcon.Error);
        }
        static void Engine_RecognizeCompletedHandler(object sender, RecognizeCompletedEventArgs e)
        {
            // string Caption = "Speech Exited.";
            // string texts = "Your can start Speech Engine again by using Edit>Speech Reco'";
            {
                SpeechSynthesizer speechSynthesizer = new SpeechSynthesizer();
                speechSynthesizer.Speak("Speech Exited.");
                speechSynthesizer.Speak("Your can start Speech Engine again by using Edit>Speech Reco menu");
                speechSynthesizer.Dispose();
            }

            // MessageBox.Show(texts, Caption, MessageBoxButtons.OK, MessageBoxIcon.Error);
        }


        public void LoadGrammar(string[] grammar)
        {
            throw new NotImplementedException();
        }


        public class Word
        {
            public Word() { }
            public string Text { get; set; }
            public string AttachedText { get; set; }
            public int IsShellCommand { get; set; }
        }

   }

}

