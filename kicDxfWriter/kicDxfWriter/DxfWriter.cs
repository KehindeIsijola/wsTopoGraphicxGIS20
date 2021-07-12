using System;
using System.Collections.Generic;
using System.Collections;
using System.IO;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Windows.Forms;
using kicDxfDoc;
using System.ComponentModel;
using System.Diagnostics;
using System.Speech.Recognition;
using System.Speech.Synthesis;

namespace kicDxfWriter
{
    enum ANGULARTYPES
    {
        ang_dms,// degree minutes second
        ang_dm,
        ang_d,
        ang_dmrup,// degree minutes with seconds roundup
        ang_drup,// degree with minute and second roundup
        ang_dd,// decimal degree
        ang_radian,// radian
        ang_grad,// grad
        ang_secs,
        ang_mins,
        ang_none
    };

    public partial class kicDxfWriter : Form
    {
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
            #region locals
        public event EventHandler<SpeechRecoEventArgs> OnSpeechRecoMessage;
        string txtSpoken = "";
        /// <summary>
        /// the engine
        /// </summary>
        SpeechRecognitionEngine speechRecognizer = null;

        /// <summary>
        /// list of predefined commands
        /// </summary>
        List<Word> words = new List<Word>();

        int PlotCount = 0;
        int rowIndexDestination = -1;
        int rowIndexFromMouseDown;
        int firstRowSelect = -1;
        int secondRowSelect = -1;
        int iBlockNotation = 0;
        int iPlotNotation = 2;
        private int numberofRowstoMove;
        DataGridViewRow rw;
        ArrayList NotesOnPlan = new ArrayList();
        // Maps letters to numbers.
        private Dictionary<char, int> CharValues = null;
        // Map digits to letters.
        private string[] ThouLetters = { "", "M", "MM", "MMM" };
        private string[] HundLetters = { "", "C", "CC", "CCC", "CD", "D", "DC", "DCC", "DCCC", "CM" };
        private string[] TensLetters = { "", "X", "XX", "XXX", "XL", "L", "LX", "LXX", "LXXX", "XC" };
        private string[] OnesLetters = { "", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX" };
        //  private int[] boolType = {|0", 1};
        private bool SwapOn = false;
        private Form childForm = null;
        const int ColumnBase = 26;
        const int DigitMax = 7; // ceil(log26(Int32.Max))
        const string Digits = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        ArrayList tpArray = new ArrayList();
        Dictionary<string, object> objectList = new Dictionary<string, object>();
        PropertiesForm proform = null;
        DataTable _dataTable = new DataTable();
        FindAndReplace far = null;
        SwapForm swapForm = null;
        CellInput cellInput = null;
        bool bSelectionMode = false;
        bool autoEvent = false;
        bool bUserSets = false;
        bool SpeechToCell = true;
        MouseButtons mouseButtons =  new MouseButtons();
        char[] delimiterChars = { ' ', ',', '.', ':', '-', '\t' };

        #endregion

        public string txtFont = "Times.ttf";
        public ArrayList arrNoOfPlotsPerBlock = new ArrayList();
        public int iNoOfPlotsPerBlock;
        public int nBlock = 1;
        public int nPlot = 0;
        public int iBlock = 0;



        public kicDxfWriter()
        {
            InitializeComponent();
        }

        private void KicDxfWriter_Load(object sender, EventArgs e)
        {
            btnNewPlot.Enabled = false;
            btnNewBlock.Enabled = false;
            addPlotToolStripMenuItem.Enabled = false;
            newBlockToolStripMenuItem.Enabled = false;
            checkedListBoxBlock.SetItemChecked(iBlockNotation, true);
            checkedListBoxPlot.SetItemChecked(iPlotNotation, true);
            chkShowRowNumbers.Checked = true;
            string[] ss = txtBoxNoOfPlots.Text.Split(delimiterChars);
            if (ss.Length != 0)
            {
                foreach (string s in ss)
                {
                    if(s != "0")
                           arrNoOfPlotsPerBlock.Add(s);
                }

            }

            AppConfig.Instance = new AppConfig();

            UpdaterHelper.GetLatestVersion();
            textBoxVergeGap.Enabled = checkBoxVergePlots.Checked;

            cellInput = new CellInput(this);
            cellInput.OnApplyMessage += FaR_OnApplyMessageSent;
            cellInput.Show();
            cellInput.Visible = false;
            dataGridView1.Rows[0].Cells[0].Value = "";
            dataGridView1.CurrentCell = dataGridView1.Rows[0].Cells[0];
            dataGridView1.Columns[0].Selected = true;
            #region speechReco
            StartSpeeh();
            #endregion
        }

        private void StartSpeeh()
            {
            try
            {
                // create the engine
                speechRecognizer = CreateSpeechEngine("de-DE");

                // hook to events
                speechRecognizer.AudioLevelUpdated += new EventHandler<AudioLevelUpdatedEventArgs>(Engine_AudioLevelUpdated);
                speechRecognizer.SpeechRecognized += new EventHandler<SpeechRecognizedEventArgs>(Engine_SpeechRecognized);
                speechRecognizer.SpeechRecognitionRejected +=  new EventHandler<SpeechRecognitionRejectedEventArgs>(Engine_SpeechRecognitionRejected);
                speechRecognizer.RecognizeCompleted +=  new EventHandler<RecognizeCompletedEventArgs>(Engine_RecognizeCompletedHandler);

                // load dictionary
                LoadGrammarAndCommands();

                // use the system's default microphone
                speechRecognizer.SetInputToDefaultAudioDevice();

                // start listening
                speechRecognizer.RecognizeAsync(RecognizeMode.Multiple);
                OnSpeechRecoMessage += FaR_OnSpeechRecoMessageSent;
            }
            catch (Exception ex)
            {
                MessageBox.Show(ex.Message, "Voice recognition failed");
            }

            }
        private void ChechkPoint(string PointID)
        {
            var drc = dataGridView1.CurrentRow;
            int cr = drc.Index;
            if (cr == 0)
                return;

            foreach (DataGridViewRow dr in dataGridView1.Rows)
            {

                if ((String)dr.Cells[0].Value.ToString() == PointID)
                {
                    drc.Cells[3].Value = dr.Cells[3].Value;
                    drc.Cells[4].Value = dr.Cells[4].Value;
                    dataGridView1.Update();
                    return;
                }
            }
        }
        private void BtnComputeXY_Click(object sender, EventArgs e)
        {
            int sr = dataGridView1.Rows.GetFirstRow(DataGridViewElementStates.Selected) + 1;
            int er = dataGridView1.Rows.GetLastRow(DataGridViewElementStates.Selected) + 1;

            if (dataGridView1.Rows.GetRowCount(DataGridViewElementStates.Selected) > 2)
            {

                for (int i = sr + 1; i <= er; i++)
                {

                    ComputeXY(dataGridView1.Rows[i]);

                }
            }
            else
            {
                var dr = dataGridView1.CurrentRow;
                ComputeXY(dr);

            }

        }
        private void ComputeBearing(DataGridViewRow dr)
        {
            if (dr.Index == 0 | RowIsEmpty(dr.Index - 1))
                return;
            if ((string.IsNullOrEmpty(dataGridView1.Rows[dr.Index - 1].Cells[3].Value.ToString())) ||
                (string.IsNullOrEmpty(dataGridView1.Rows[dr.Index - 1].Cells[4].Value.ToString())) ||
                (string.IsNullOrEmpty(dataGridView1.Rows[dr.Index].Cells[3].Value.ToString())) ||
                (string.IsNullOrEmpty(dataGridView1.Rows[dr.Index].Cells[4].Value.ToString())))
                return;

            double x1 = Convert.ToDouble(dataGridView1.Rows[dr.Index - 1].Cells[4].Value);
            double x2 = Convert.ToDouble(dataGridView1.Rows[dr.Index].Cells[4].Value);
            double y1 = Convert.ToDouble(dataGridView1.Rows[dr.Index - 1].Cells[3].Value);
            double y2 = Convert.ToDouble(dataGridView1.Rows[dr.Index].Cells[3].Value);
            Geometrical gm = new Geometrical();
            double distance = gm.DistanceFromXY(x1, y1, x2, y2);
            Angle bearing = new Angle();
            dr.Cells[1].Value = bearing.Rtodms(gm.BearingFromXY(x1, y1, x2, y2));
            dr.Cells[2].Value = distance.ToString("F4");
            dataGridView1.InvalidateRow(dr.Index);
            return;

        }
        private void ComputeXandY(DataGridViewRow dr)
        {
            if (dr.Index == 0 || RowIsEmpty(dr.Index - 1))
                return;
            if ((string.IsNullOrEmpty(dr.Cells[1].Value.ToString())) ||
                      (string.IsNullOrEmpty(dr.Cells[2].Value.ToString())))
                return;

                string brg = dr.Cells[1].Value.ToString();

            if (brg.Length == 0) return;
            //   if (brg.IndexOf('.') >= 0) return;// bearing not to have dot

            Angle bearing = new Angle(brg);
            dr.Cells[1].Value = bearing.Result;
            string dst = dr.Cells[2].Value.ToString();
            if (dst.Length == 0) return;
            string north = dataGridView1.Rows[dr.Index - 1].Cells[3].Value.ToString();
            if (north.Length == 0) return;
            string east = dataGridView1.Rows[dr.Index - 1].Cells[4].Value.ToString();
            if (east.Length == 0) return;
            double easting = Convert.ToDouble(east) + Convert.ToDouble(dst) * Math.Sin(bearing.radianValue);
            double northing = Convert.ToDouble(north) + Convert.ToDouble(dst) * Math.Cos(bearing.radianValue);
            dr.Cells[3].Value = Math.Round(northing, 4).ToString();
            dr.Cells[4].Value = Math.Round(easting, 4).ToString();
            dataGridView1.InvalidateRow(dr.Index);
            return;

        }
        private void ComputeXY(DataGridViewRow dr)
        {
            if (dr.Index == 0)
                return;

                ComputeXandY(dr);
        }
        private void BtnComputeBrg_Click(object sender, EventArgs e)
        {
            ComputeBearing(dataGridView1.CurrentRow);
        }
        private void DoBackCompute(int fromRow, int ToRow)
        {
            Geometrical gm = new Geometrical();
            for (int r = fromRow; r < ToRow; r++)
            {
                DataGridViewRow cr = dataGridView1.Rows[r];
                DataGridViewRow nr = dataGridView1.Rows[r + 1];
                if (RowIsEmpty(cr.Index))
                    continue;
                if (RowIsEmpty(nr.Index))
                    continue;

                double x1 = Convert.ToDouble(cr.Cells[4].Value);
                double x2 = Convert.ToDouble(nr.Cells[4].Value);
                double y1 = Convert.ToDouble(cr.Cells[3].Value);
                double y2 = Convert.ToDouble(nr.Cells[3].Value);
                double distance = gm.DistanceFromXY(x1, y1, x2, y2);
                Angle bearing = new Angle();
                nr.Cells[1].Value = bearing.Rtodms(gm.BearingFromXY(x1, y1, x2, y2));
                nr.Cells[2].Value = distance.ToString("F3");
            }
            dataGridView1.Update();

        }
        private void BtnHelp_Click(object sender, EventArgs e)
        {
            Help.ShowHelp(this, AppDomain.CurrentDomain.BaseDirectory + "\\kicDxfCreator.chm", HelpNavigator.Topic, "afx_Dxf.htm");
        }
        private void HelpTopicsToolStripMenuItem_Click(object sender, EventArgs e)
        {
            Help.ShowHelp(this, AppDomain.CurrentDomain.BaseDirectory + "\\kicDxfCreator.chm", HelpNavigator.Topic, "afx_Dxf.htm");

        }

        private void BtnCreateDxf_Click(object sender, EventArgs e)
        {
            //int iStart = 0;
            CreateACADDXF(/*iStart*/);

        }

        private void BtnExitApp_Click(object sender, EventArgs e)
        {
            Close();
        }
        /// <summary>
        /// Add or Insert Rows at current location
        /// </summary>
        /// <param name="sender"></param>
        /// <param name="e"></param>
        private void BtnInsertRow_Click(object sender, EventArgs e)
        {
            InsertRow();
        }

        private void InsertRow(bool fromNoVoice = true)
        {
            autoEvent = true;
            int nRows = 1;
            if(fromNoVoice)
            {
                AddingRows ar = new AddingRows();
                if (ar.ShowDialog() == DialogResult.Cancel)
                    return;
                nRows = Convert.ToInt16(ar.textBoxAddRow.Text);

            }

            int index = dataGridView1.CurrentRow.Index;
            if (index == dataGridView1.Rows.Count - 1)
                dataGridView1.Rows.Add(nRows);
            else
            {
                if (dataGridView1.CurrentRow.Index != 0)
                {
                    dataGridView1.Rows.Insert(index, nRows);
                    var addedRow = dataGridView1.Rows[index];
                    for (int i = 0; i < dataGridView1.Columns.Count; i++)
                        addedRow.Cells[i].Value = "";

                }
            }
            dataGridView1.Update();

        }
        private void BtnDeleteRow_Click(object sender, EventArgs e)
        {
            DeleteRow();
        }

        private void DeleteRow()
        {
            autoEvent = true;

            if (dataGridView1.SelectedRows.Count > 2)
            {
                int iStart = dataGridView1.Rows.GetFirstRow(DataGridViewElementStates.Selected);// + 1;
                int iEnd = dataGridView1.Rows.GetLastRow(DataGridViewElementStates.Selected);// + 1;

                for(int r = iStart; r <= iEnd; r++)// each (DataGridViewRow r in dataGridView1.SelectedRows)
                {
                    dataGridView1.Rows.RemoveAt(r);
                }
                dataGridView1.Update();
            }
            else
            {
                    DataGridViewRow r = dataGridView1.CurrentRow;
                    if(!r.IsNewRow)
                    {

                        dataGridView1.Rows.Remove(r);
                        dataGridView1.Update();
                    }

            }

        }
        private DataTable GetData(ref int iStart, ref int iEnd)
        {
            // check end of useful(non empty) rows of datagridview
            int i = 0;
            for (i = dataGridView1.RowCount - 1; i < 2; i--)
            {
                if (RowIsEmpty(i - 1))
                    dataGridView1.Rows.RemoveAt(i);
                else
                    break;
            }
            dataGridView1.Update();

            DataTable dataTable = new DataTable();
            DataRow row;

            foreach (DataGridViewColumn dc in dataGridView1.Columns)
            {
                DataColumn column = new DataColumn(dc.Name)
                {
                    DataType = System.Type.GetType("System.String"),
                    AutoIncrement = false,
                    Caption = dc.Name,
                    ReadOnly = false,
                    Unique = false
                };
                dataTable.Columns.Add(column);
            }

            iStart = dataGridView1.Rows.GetFirstRow(DataGridViewElementStates.Selected);
            iEnd = dataGridView1.Rows.GetLastRow(DataGridViewElementStates.Selected);
            if (dataGridView1.SelectedRows.Count > 2)
            {

                for (int r = iStart; r <= iEnd; r++) // each (DataGridViewRow dr in dataGridView1.SelectedRows)
                {
                    DataGridViewRow dr = dataGridView1.Rows[r];
                    if (RowIsEmpty(dr.Index) || (String)dr.Cells[0].Value == "PointID")
                        continue;

                    row = dataTable.NewRow();
                    for (int c = 0; c < dataGridView1.Columns.Count; c++)
                    {
                        if ((String)dr.Cells[c].Value == null)
                        {
                            row[dataGridView1.Columns[c].Name] = "";
                            continue;
                        }
                        row[dataGridView1.Columns[c].Name] = dr.Cells[c].Value.ToString();
                    }
                    dataTable.Rows.Add(row);
                }
            }
            else
            {
                ProgressDialog pd = new ProgressDialog(dataGridView1.Rows.Count - 1);
                pd.Show();

                foreach (DataGridViewRow dr in dataGridView1.Rows)
                {
                    if (RowIsEmpty(dr.Index) || (String)dr.Cells[0].Value == "PointID")
                        continue;

                    row = dataTable.NewRow();
                    for (int c = 0; c < dataGridView1.Columns.Count; c++)
                    {
                        if ((String)dr.Cells[c].Value == null)
                        {
                            row[dataGridView1.Columns[c].Name] = "";
                        }
                        else
                        {
                           row[dataGridView1.Columns[c].Name] = dr.Cells[c].Value.ToString();
                        }
                    }
                    dataTable.Rows.Add(row);
                    pd.UpdateTrackBar(dr.Index);
                }
                iEnd = dataTable.Rows.Count;
                iStart = 0;
                pd.Visible = false;
            }

            return dataTable;
        }
        private void CreateACADDXF(/*int iStart, int iEnd*/)
        {
            int iStart = 0;
            int iEnd = 0;

            DataTable dataTable = GetData(ref iStart, ref iEnd);

            if (dataGridView1.SelectedRows.Count > 0)
                iEnd++;// required for dxf call
            else
                iEnd = dataTable.Rows.Count - 1;

            InitializeProperties();

            Form1 frm = new Form1();
            //           int AutoCadVersion = 8;
            frm.ShowDialog(); //== System.Windows.Forms.DialogResult.OK)
                              //          MessageBox.Show(AutoCadVersion.ToString());
            AutoCadHeader ah = new AutoCadHeader(64, (int)frm.comboBox1.SelectedIndex, 0.8);
            
            kicDxfDoc.Program dxf = new kicDxfDoc.Program();
            dxf.WriteAutoCadDXF(ref dataTable, ref iStart, ref iEnd, ref objectList, ref ah, ref NotesOnPlan, chkCustomisePaper.Checked);

        }

        private void InitializeProperties()
        {
            #region AutoCAD Settings
            if (tpArray.Count > 0)
                return;
            object s = null;
            Microsoft.Win32.RegistryKey key;
            key = Microsoft.Win32.Registry.CurrentUser.CreateSubKey("Settings/Kehinde Isijola And Company");
            if(!bUserSets)
            {
            s = key.GetValue("BorderGap", "10.0");//0
            objectList["BorderGap"] = s;
            s = key.GetValue("PlanNo", "");//1
            objectList["PlanNo"] = s;
            s = key.GetValue("SurName", "Kehinde O. Isijola, B.SC(Hons), M.SC, FNIS");
            objectList["SurName"] = s;
            s = key.GetValue("TitleOfSurvey", "{\\LKehinde Isijola And Co}");
            objectList["TitleOfSurvey"] = s;
            s = key.GetValue("Locality", "Mowe");
            objectList["Locality"] = s;
            s = key.GetValue("LGA", "Obafemi/Owode Local Govt. Area");
            objectList["LGA"] = s;
            s = key.GetValue("StateProvinceRegion", "Ogun");
            objectList["StateProvinceRegion"] = s;
            s = key.GetValue("DateOfSurvey", "");
            objectList["DateOfSurvey"] = s;
            s = s = key.GetValue("Scale", "500");
            objectList["Scale"] = s;
            s = key.GetValue("GridIntervalY", "50.0");
            objectList["GridIntervalY"] = s;
            s = key.GetValue("GridIntervalX", "50.0");
            objectList["GridIntervalX"] = s;
            s = key.GetValue("SurveyorsAdd", "Kehinde Isijola And Co;Block D Plot 2 Road F;Sparklight Estate;Km2, Lagos-Ibadan Express Road;Isheri, Ogun State;Tel:08033027256");
            objectList["SurveyorsAdd"] = s;
            objectList["textBoxVergeGap"] = textBoxVergeGap.Text.ToString();
            s = key.GetValue("RefPlanNo", "XXXXXXX");
            objectList["RefPlanNo"] = s;
            s = key.GetValue("Designation", "Surveyor");
            objectList["Designation"] = s;
            s = key.GetValue("CoordinatesOrigin", "UTM Zone31");
            objectList["CoordinatesOrigin"] = s;
            int ld = 3;
            objectList["ListDivisons"] = ld.ToString();
            objectList["OutputFolder"] = "C:\\Users\\KEHINDE ISIJOLA\\Documents\\kicDxfWriter\\";
            objectList["PerBlockListing"] = "0";
            objectList["PhoneNo"] = "08033027256";
            objectList["RegistrationNo"] = "0807";
            objectList["VergePlot"] = checkBoxVergePlots.Checked ? "1 ": "0";
            objectList["BluePaperPrinting"] = chkBluePaper.Checked ? "1" : "0";
            }

            s = key.GetValue("DistanceUnit", "m");
            objectList["DistanceUnit"] = s;
            s = key.GetValue("dbTextSize", "1.2");
            objectList["dbTextSize"] = s;
            s = key.GetValue("beaconIdTextSize", "1.2");
            objectList["beaconIdTextSize"] = s;
            s = key.GetValue("coordTextSize", "1.5");
            objectList["coordTextSize"] = s;
            s = key.GetValue("PlanNoTextSize", "1.5");
            objectList["PlanNoTextSize"] = s;
            s = key.GetValue("SurNameTextSize", "1.5");
            objectList["SurNameTextSize"] = s;
            s = key.GetValue("DateTextSize", "1.5");
            objectList["DateTextSize"] = s;
            s = key.GetValue("TitleTextSize", "2.0");
            objectList["TitleTextSize"] = s;
            s = key.GetValue("TitleBuddyTextSize", "1.5");
            objectList["TitleBuddyTextSize"] = s;
            s = key.GetValue("PointStyle", "64");
            objectList["PointStyle"] = s;
            s = key.GetValue("OrientTextSize", "1.2");
            objectList["OrientTextSize"] = s;
            s = key.GetValue("ScaleTextSize", "1.0");
            objectList["ScaleTextSize"] = s;
            s = key.GetValue("BlockPlotTextSize", "1.2");
            objectList["BlockPlotTextSize"] = s;
            s = key.GetValue("ShowArea", chkShowArea.Checked ? "1" : "0");
            objectList["ShowArea"] = s;
            s = key.GetValue("ShowAreaList", chkShowAreaList.Checked ? "1" : "0");
            objectList["ShowAreaList"] = s;
            s = key.GetValue("AreaListingTextSize", "1.0");
            objectList["AreaListingTextSize"] = s;
            s = key.GetValue("AreaTextSize", "1.2");
            objectList["AreaTextSize"] = s;
            s = key.GetValue("OrPlanItemsTextSize", "1.2");
            objectList["OrPlanItemsTextSize"] = s;
            s = key.GetValue("PlotNotation", "1");
            objectList["PlotNotation"] = s;
            iPlotNotation = Convert.ToInt32(s);
            s = key.GetValue("BlockNotation", "1");
            objectList["BlockNotation"] = s;
            iBlockNotation = Convert.ToInt32(s);
            objectList["textFont"] = "Arial.ttf";
            objectList["DrawRed"] = chkRecordCopy.Checked ? "1" : "0";
            objectList["DrawImage"] = chkImageStamp.Checked ? "1" : "0";
            objectList["DrawProvisionalText"] = chkProvisional.Checked ? "1" : "0";

            #endregion

        }
        private void Header()
        {
            int i = dataGridView1.CurrentRow.Index;
            if (RowIsEmpty(i))
            {
                dataGridView1.Rows[i].Cells[0].Value = "PointID";
                dataGridView1.Rows[i].Cells[1].Value = "Bearing";
                dataGridView1.Rows[i].Cells[2].Value = "Distance";
                dataGridView1.Rows[i].Cells[3].Value = "Northing";
                dataGridView1.Rows[i].Cells[4].Value = "Easting";
                dataGridView1.Rows[i].Cells[5].Value = "Height";
                dataGridView1.Rows[i].Cells[6].Value = "NotesAndComments";
                dataGridView1.Rows[i].Cells[7].Value = "TagComment";
                dataGridView1.Rows[i].Cells[8].Value = "Property Title";
                dataGridView1.Update();
            }
        }
        private void ReadFromCSV()
        {
            OpenFileDialog sfd = new OpenFileDialog();
            sfd.Filter = "CSV (*.csv)|*.csv";
            sfd.FileName = "DxfCreator.csv";
            sfd.CheckPathExists = true;

            if (sfd.ShowDialog() == DialogResult.OK)
            {
                if (!File.Exists(sfd.FileName))
                {
                    MessageBox.Show("File must exit and have been saved through dxf writer");
                    return;
                }
            }
            else if (sfd.ShowDialog() == DialogResult.Cancel)
            {
                return;
            }

            string[] output = System.IO.File.ReadAllLines(sfd.FileName, System.Text.Encoding.UTF8);
            string[] columns = output[0].Split(',');
            int columnCount = columns.Count<string>();

            if (columnCount != 9)
            {
                MessageBox.Show("Warning:Imported data different column size");
                return;
            }
            int i;
            for (i = 0; i < columnCount; i++)
            {
                if (columns[i] != dataGridView1.Columns[i].HeaderText)
                    dataGridView1.Columns[i].HeaderText = columns[i];
            }
            for (i = 1; i < output.Count<string>(); i++)
            {
                string[] str = output[i].Split(',');
                dataGridView1.Rows.Add(str);
                int r = i - 1;
                int j;
                if ((r % 2 == 0))
                {
                    for (j = 0; j < columnCount; j++)
                    {
                        dataGridView1.Rows[r].Cells[j].Style.ForeColor = Color.Red;
                    }
                }
                else
                {
                    for (j = 0; j < columnCount; j++)
                    {
                        dataGridView1.Rows[r].Cells[j].Style.ForeColor = Color.Black;
                    }

                }
            }
            //this.Text.IndexOf(':');
            this.Text = this.Text + " :" + sfd.FileName;
            Update();

            for (i = dataGridView1.RowCount - 1; i < 2; i--)
            {
                if (RowIsEmpty(i - 1))
                    dataGridView1.Rows.RemoveAt(i);
                else
                    break;
            }
            dataGridView1.Update();
        }
        private void SaveToCSV()
        {
            SaveFileDialog sfd = new SaveFileDialog();
            sfd.Filter = "CSV (*.csv)|*.csv";
            sfd.FileName = "DxfCreator.csv";

            if (sfd.ShowDialog() == DialogResult.OK)
            {
                if (File.Exists(sfd.FileName))
                {
                    try
                    {
                        File.Delete(sfd.FileName);
                    }
                    catch (IOException ex)
                    {
                        MessageBox.Show("It wasn't possible to write the data to the disk." + ex.Message);
                    }
                }
                int columnCount = dataGridView1.ColumnCount;
                string columnNames = "";
                string[] output = new string[dataGridView1.Rows.Count + 1];
                foreach (DataGridViewColumn dc in dataGridView1.Columns)
                {
                    columnNames += dc.Name + ",";
                }
                output[0] = columnNames.Substring(0, columnNames.Length - 1);
                int i = 1;
                foreach (DataGridViewRow dr in dataGridView1.Rows)
                {
                    if (dr.Index == dataGridView1.RowCount - 1)
                        break;
                    string str = "";

                    for (int j = 0; j < columnCount; j++)
                    {
                        if ((String)dr.Cells[j].Value == null)
                        {
                            str += ",";
                            continue;
                        }
                        if (j == columnCount - 1)
                            str += dr.Cells[j].Value.ToString();
                        else
                            str += dr.Cells[j].Value.ToString() + ",";
                    }
                    output[i] = str.Substring(0, str.Length);
                    i++;
                }

                System.IO.File.WriteAllLines(sfd.FileName, output, System.Text.Encoding.UTF8);
                this.Text = this.Text + " :" + sfd.FileName;
                Update();

            }
        }


        void FaR_OnSpeechRecoMessageSent(object sender, SpeechRecoEventArgs e)
        {
            var dc = dataGridView1.Columns;
            var dcc = dataGridView1.CurrentCell;
            var dcr = dataGridView1.CurrentRow;
            switch(e.TxtCommand)
            {
                case "ColumnLeft":
                    {
                        if (dc.Count >= 1 && dcc.ColumnIndex > 0 && dcc.ColumnIndex < dc.Count - 1)
                        {
                            int i = dataGridView1.CurrentCell.ColumnIndex - 1;
                            dataGridView1.CurrentCell = dataGridView1[i, dataGridView1.CurrentRow.Index];
                        }
                        break;
                    }
                case "ColumnRight":
                    {
                        if (dc.Count >= 1 && dcc.ColumnIndex > 0 && dcc.ColumnIndex < dc.Count - 2)
                        {
                            int i = dcc.ColumnIndex + 1;
                            dcc = dataGridView1[i, dcr.Index];
                        }
                        break;
                    }
                case "RowUp":
                {
                        if (dataGridView1.Rows.Count > 1)
                        {
                            int i = dcr.Index - 1;
                            dcr.Selected = false;
                            dataGridView1.Rows[i].Selected = true;
                            dataGridView1.Rows[i].Cells[0].Selected = true;

                        }
                         break;
                   }
                case "RowDown":
                    {
                        if (dataGridView1.CurrentRow.Index < dataGridView1.Rows.Count - 2)
                        {
                            int i = dcr.Index + 1;
                            dcr.Selected = false;
                            dataGridView1.Rows[i].Selected = true;
                            dataGridView1.Rows[i].Cells[0].Selected = true;

                        }
                        break;

                    }
                case "FirstRow":
                    {
                       if(!string.IsNullOrEmpty(e.TxtSpeech))
                        {
                           firstRowSelect = Convert.ToInt32(e.TxtSpeech);
                        }
                       else
                        {
                            MessageBox.Show("Textbox is empty");
                        }
                       break;
                    }
                case "SecondRow":
                    {
                        if (!string.IsNullOrEmpty(e.TxtSpeech))
                        {
                            secondRowSelect = Convert.ToInt32(e.TxtSpeech);
                        }
                        else
                        {
                            MessageBox.Show("Textbox is empty");
                        }
                        break;
                    }
                case "Select":
                    {
                        if (firstRowSelect >= 0 && secondRowSelect >= 0 && secondRowSelect <= dataGridView1.Rows.Count - 1 && firstRowSelect <= secondRowSelect)
                        {
                            for (int i = firstRowSelect; i <= secondRowSelect; i++)
                                dataGridView1.Rows[i].Selected = true;
                            firstRowSelect = secondRowSelect = -1;
                        }
                        break;
                    }
                case "Update":
                    {
                       // dataGridView1.CurrentCell.Value = e.TxtSpeech;
                        break;
                    }
                case "AddRow":
                    {
                        InsertRow(false);
                        break;
                    }
                case "DelRow":
                    {
                        DeleteRow();
                        break;
                    }
                case "FileSafe":
                    {
                        SaveToCSV();
                        break;
                    }
                case "FileRead":
                    {
                        ReadFromCSV();
                        break;
                    }
                case "AppExit":
                    {
                        Close();
                        break;
                    }
                case "ComputeArea":
                    {
                        ComputeArea();
                        break;
                    }
                case "ComputeXY":
                    {
                        int sr = dataGridView1.Rows.GetFirstRow(DataGridViewElementStates.Selected) + 1;
                        int er = dataGridView1.Rows.GetLastRow(DataGridViewElementStates.Selected) + 1;

                        if (dataGridView1.Rows.GetRowCount(DataGridViewElementStates.Selected) > 2)
                        {

                            for (int i = sr + 1; i <= er; i++)
                            {

                                ComputeXY(dataGridView1.Rows[i]);

                            }
                        }
                        else
                        {
                            var dr = dataGridView1.CurrentRow;
                            ComputeXY(dr);

                        }
                        break;
                    }
                case "ComputeBearing":
                    {
                        ComputeBearing(dataGridView1.CurrentRow);
                        break;
                    }
                case "HelpAbout":
                    {
                        AboutBoxDxfWriter aboutBoxDxf = new AboutBoxDxfWriter();
                        aboutBoxDxf.ShowDialog();
                        break;
                    }
                case "Column0":
                    {
                        if (dcc.ColumnIndex != 0 )
                        {
                            dataGridView1.CurrentCell = dataGridView1[0, dataGridView1.CurrentRow.Index];
                        }
                        break;
                    }
                case "Column1":
                    {
                        if (dcc.ColumnIndex != 1)
                        {
                            dataGridView1.CurrentCell = dataGridView1[1, dataGridView1.CurrentRow.Index];
                        }
                        break;
                    }
                case "Column2":
                    {
                        if (dcc.ColumnIndex != 2)
                        {
                            dataGridView1.CurrentCell = dataGridView1[2, dataGridView1.CurrentRow.Index];
                        }
                        break;
                    }
                case "Column3":
                    {
                        if (dcc.ColumnIndex != 3)
                        {
                            dataGridView1.CurrentCell = dataGridView1[3, dataGridView1.CurrentRow.Index];
                        }
                        break;
                    }
                case "Column4":
                    {
                        if (dcc.ColumnIndex != 4)
                        {
                            dataGridView1.CurrentCell = dataGridView1[4, dataGridView1.CurrentRow.Index];
                        }
                        break;
                    }
                case "Column5":
                    {
                        if (dcc.ColumnIndex != 5)
                        {
                            dataGridView1.CurrentCell = dataGridView1[5, dataGridView1.CurrentRow.Index];
                        }
                        break;
                    }
                case "Column6":
                    {
                        if (dcc.ColumnIndex != 6)
                        {
                            dataGridView1.CurrentCell = dataGridView1[6, dataGridView1.CurrentRow.Index];
                        }
                        break;
                    }
                case "Column7":
                    {
                        if (dcc.ColumnIndex != 7)
                        {
                            dataGridView1.CurrentCell = dataGridView1[7, dataGridView1.CurrentRow.Index];
                        }
                        break;
                    }
                case "Column8":
                    {
                        if (dcc.ColumnIndex != 8)
                        {
                            dataGridView1.CurrentCell = dataGridView1[8, dataGridView1.CurrentRow.Index];
                        }
                        break;
                    }
                case "CreateDXF":
                    {
                        if (!RowIsEmpty(0) || !RowIsEmpty(1) || !RowIsEmpty(2))
                        {
                            CreateACADDXF(/*iStart*/);
                        }
                        break;
                    }
                case "Stamp":
                   {
                        chkProvisional.Checked = !chkProvisional.Checked;
                        break;
                    }
                case "AreaWithinPlots":
                    {
                        chkShowArea.Checked = !chkShowArea.Checked;
                        break;
                    }
                case "AreaLists":
                    {
                        chkShowAreaList.Checked = !chkShowAreaList.Checked;
                        break;
                    }
                case "VergePlots":
                    {
                        checkBoxVergePlots.Checked =!checkBoxVergePlots.Checked;
                        textBoxVergeGap.Enabled = checkBoxVergePlots.Checked;
                        break;
                    }
                case "RecordCopy":
                    {
                        chkRecordCopy.Checked = !chkRecordCopy.Checked;
                        checkBoxVergePlots.Enabled = !chkRecordCopy.Checked;
                        break;
                    }
                case "ImageStamp":
                    {
                        chkImageStamp.Checked = !chkImageStamp.Checked;
                        break;
                    }
                case "CustomizePaper":
                    {
                        chkCustomisePaper.Checked = !chkCustomisePaper.Checked;
                        break;
                    }
                case "BluePaper":
                    {
                        chkBluePaper.Checked = !chkBluePaper.Checked;
                        break;
                    }
                case "AnnotateLots":
                    {
                        checkedListBoxPlot.Enabled = checkBoxAnnotateLots.CheckState == CheckState.Checked;
                        checkedListBoxBlock.Enabled = checkBoxAnnotateLots.CheckState == CheckState.Checked; ;
                        break;
                    }
                case "RowNumbers":
                    {
                        chkShowRowNumbers.Checked = !chkShowRowNumbers.Checked;
                        dataGridView1.Invalidate();
                        break;
                    }
                case "EditNotes":
                    {
                        chkEditComment.Checked = !chkEditComment.Checked;
                        break;
                    }
                case "RepeatHeader":
                    {
                        chkBoxRepeatHeader.Checked = !chkBoxRepeatHeader.Checked;
                        break;
                    }
                case "ExitApp":
                    {
                        Close();
                        break;
                    }
                case "Adjust":
                    {
                        Adjust();
                        break;
                    }
                case "BlockRoman":
                    {
                        iBlockNotation = 0;
                        checkedListBoxBlock.SetItemChecked(iBlockNotation, true);
                        break;
                    }
                case "BlockLetter":
                    {
                        iBlockNotation = 1;
                        checkedListBoxBlock.SetItemChecked(iBlockNotation, true);
                        break;
                    }
                case "BlockArabic":
                    {
                        iBlockNotation = 2;
                        checkedListBoxBlock.SetItemChecked(iBlockNotation, true);
                        break;
                    }
                case "PlotRoman":
                    {
                        iPlotNotation = 0;
                        checkedListBoxPlot.SetItemChecked(iPlotNotation, true);
                        break;
                    }
                case "PlotLetter":
                    {
                        iPlotNotation = 1;
                        checkedListBoxPlot.SetItemChecked(iPlotNotation, true);
                        break;
                    }
                case "PlotArabic":
                    {
                        iPlotNotation = 2;
                        checkedListBoxPlot.SetItemChecked(iPlotNotation, true);
                        break;
                    }

                default:
                    {
                        break;
                    }
            }
        }

        void FaR_OnApplyMessageSent(object sender, ApplyEventArgs e)
        {
            //CellInput cellInput = (CellInput)sender;
            dataGridView1.CurrentCell.Value = e.strValue;
        }

        void FaR_OnSwapMessageSent(object sender, SwapEventArgs e)
        {
            SwapForm sf = (SwapForm)sender;
            sf.Visible = true;

            if (e.FirstRowButton)
            {
                sf.textBoxFirstRow.Text = dataGridView1.CurrentRow.Index.ToString();
            }
            else if (e.LastRowButton)
            {
                sf.textBoxLastRow.Text = dataGridView1.CurrentRow.Index.ToString();
            }
            else if (e.Column1Button)
            {
                e.strColumn1 = dataGridView1.CurrentRow.HeaderCell.OwningColumn.HeaderText;
                sf.textBoxColumn1.Text = e.strColumn1;
            }
            else if (e.Column2Button)
            {
                e.strColumn2 = dataGridView1.CurrentRow.HeaderCell.OwningColumn.HeaderText;
                sf.textBoxColumn2.Text = e.strColumn2;
            }
            else if(e.SwapButton)
            {
                DataGridViewRow row = null;

                autoEvent = true;
                int iStart;// = dataGridView1.Rows.GetFirstRow(DataGridViewElementStates.Selected);// + 1;
                int iEnd;// = dataGridView1.Rows.GetLastRow(DataGridViewElementStates.Selected);// + 1;
                string strCol1 = swapForm.textBoxColumn1.Text.ToString();
                string strCol2 = swapForm.textBoxColumn2.Text.ToString();
                iStart = Convert.ToInt32(swapForm.textBoxFirstRow.Text.ToString());
                iEnd = Convert.ToInt32(swapForm.textBoxLastRow.Text.ToString());

                if (iEnd - iStart /*dataGridView1.SelectedRows.Count*/ > 1)
                {
                    for (int i = iStart; i <= iEnd; i++)// each (DataGridViewRow r in dataGridView1.Rows.selected)
                    {
                        row = dataGridView1.Rows[i];
                        object tmp = row.Cells[strCol1].Value;
                        row.Cells[strCol1].Value = row.Cells[strCol2].Value;
                        row.Cells[strCol2].Value = tmp;

                    }

                }
                else
                {

                    for (int i = 0; i < dataGridView1.Rows.Count; i++)// each (DataGridViewRow r in dataGridView1.Rows)
                    {
                        row = dataGridView1.Rows[i];
                        object tmp = row.Cells[strCol1].Value;
                        row.Cells[strCol1].Value = row.Cells[strCol2].Value;
                        row.Cells[strCol2].Value = tmp;

                    }
                }
                autoEvent = false;

                dataGridView1.Update();


            }
        }

        void FaR_OKButtonClick(object sender, MyEventArgs e)// Find and Replace Delegate
        {
            if (e.FindOrReplace == "R")
            {
                // Use properties from event args and set data in this form
                int c = e.CommentColumn ? 6 : 0;

                int rows = dataGridView1.Rows.Count;
                for (int i = 0; i < rows - 1; i++)
                {
                    if (e.MatchWholeWord)
                        if (dataGridView1[c, i].Value.ToString().Length != e.FindText.Length)
                            continue;
                    dataGridView1[c, i].Value = dataGridView1[c, i].Value.ToString().Replace(e.FindText, e.ReplaceText);
                }
                dataGridView1.Refresh();

            }
            else if (e.FindOrReplace == "S")
            {
                int c = e.CommentColumn ? 6 : 0;

                int rows = dataGridView1.Rows.Count;
                for (int i = e.NextSearch; i < rows - 1; i++)
                {
                    if (e.MatchWholeWord)
                        if (dataGridView1[c, i].Value.ToString().Length != e.FindText.Length)
                            continue;
                    if (dataGridView1[c, i].Value.ToString() == e.FindText.ToString())
                    {
                        dataGridView1.FirstDisplayedScrollingRowIndex = i;
                        dataGridView1.Update();
                        far.nextSearch++;
                        return;
                    }
                }

            }
        }

        private void FindAndReplaceToolStripMenuItem_Click(object sender, EventArgs e)
        {
            far = new FindAndReplace();
            far.OKButtonClick += FaR_OKButtonClick;
            far.ShowDialog(this);
        }
        public void OnProcessArea(ref DataGridView dg, int fromRow, int ToRow)
        {
            string str;
            Geometrical gm = new Geometrical();
            //  object ob = dg;
            double area = gm.Area(dg, fromRow, ToRow, 3, 4);
            str = "Area = " + area.ToString("F2") + "sq.m";
            dataGridView1.Rows[fromRow + 2].Cells["NotesAndComments"].Value = str;
            str = "Area = " + (area / 10000.0).ToString("F4") + "Ha";
            dataGridView1.Rows[fromRow + 3].Cells["NotesAndComments"].Value = str;
            AnnotateParcel(ref dg, fromRow);
            btnNewPlot.Enabled = true;
            btnNewBlock.Enabled = true;
            addPlotToolStripMenuItem.Enabled = true;
            newBlockToolStripMenuItem.Enabled = true;
            dataGridView1.Update();
            PlotCount++;
        }
        private void ComputeArea()
        {
            {
                int iStart = 0, iEnd = 0, iRowIndex = 0, iBlock = 0;
                bool noTitle = false;
                string s = arrNoOfPlotsPerBlock[iBlock].ToString();
                if (s != "")
                    iNoOfPlotsPerBlock = Convert.ToInt32(s);

                if (dataGridView1.SelectedRows.Count > 2)
                {
                    iStart = dataGridView1.Rows.GetFirstRow(DataGridViewElementStates.Selected);
                    iEnd = dataGridView1.Rows.GetLastRow(DataGridViewElementStates.Selected);

                    OnProcessArea(ref dataGridView1, iStart, iEnd);
                }
                else
                {
                    //       _dataTable = GetData();
                    string firstPoint = "";
                    string secondPoint = "";


                    do
                    {
                        if (iRowIndex == dataGridView1.Rows.Count - 1)
                            break;

                        while (SkipPointRow(iRowIndex))
                        {
                            iRowIndex++;// advance to non empty row or beyond PointID
                            if (iRowIndex >= dataGridView1.Rows.Count - 1)
                                return;
                        }
                        iStart = iRowIndex;
                        firstPoint = dataGridView1.Rows[iRowIndex].Cells["PointID"].Value.ToString();
                        iRowIndex++;// Advance to next row

                        do
                        {
                            if (iRowIndex == dataGridView1.Rows.Count - 1)
                                break;

                            secondPoint = dataGridView1.Rows[iRowIndex].Cells["PointID"].Value.ToString();
                            iEnd = iRowIndex;

                            //if (string.IsNullOrWhiteSpace(dataGridView1.Rows[iRowIndex].Cells["TitleCol"].Value.ToString()))
                            if (dataGridView1.Rows[iRowIndex].Cells["TitleCol"] == null ||
                                string.IsNullOrEmpty(dataGridView1.Rows[iRowIndex].Cells["TitleCol"].ToString()))
                                    noTitle = true;

                            iRowIndex++;
                        }
                        while (firstPoint != secondPoint);

                        if (noTitle)
                        {
                            dataGridView1.Rows[iEnd].Cells["TitleCol"].Value = "Owner " + IndexToColumn(++nPlot); // write dommy title
                        }

                        OnProcessArea(ref dataGridView1, iStart, iEnd);
                        iStart = iEnd;



                    } while (dataGridView1.Rows.Count != iEnd);
                }

            }

        }
        private void BtnComputeArea_Click(object sender, EventArgs e)
        {
            ComputeArea();
        }

        void AnnotateParcel(ref DataGridView dg, int fromRow)
        {

            string strBlock = "Block : ";
            string strPlot = "Plot : ";

            if(arrNoOfPlotsPerBlock.Count > 1)
            {
                if (nPlot > iNoOfPlotsPerBlock)
                {
                   iBlock++;
                   nPlot = 1;
                   nBlock++;
                   iNoOfPlotsPerBlock = Convert.ToInt32(arrNoOfPlotsPerBlock[iBlock]);
                }
            }

            if (iBlockNotation == 0)// Block in Roman Numerals
                strBlock += ArabicToRoman(nBlock);
            else if (iBlockNotation == 1)// Block in letters
                strBlock += IndexToColumn(nBlock);
            else// Block in Arabic Numeral;
                strBlock += nBlock.ToString();
            if (iPlotNotation == 0)// Block in Roman Numerals
                strPlot += ArabicToRoman(nPlot);
            else if (iPlotNotation == 1)// Block in letters
                strPlot += IndexToColumn(nPlot);
            else// Block in Arabic Numeral;
                strPlot += nPlot.ToString();
            //nPlot++;

            dg.Rows[fromRow].Cells["NotesAndComments"].Value = strPlot;
            dg.Rows[fromRow + 1].Cells["NotesAndComments"].Value = strBlock;
            textBoxBlock.Update();
            textBoxPlot.Update();

        }
        // Convert Roman numerals to an integer.
        public int RomanToArabic(string roman)
        {
            // Initialize the letter map.
            if (CharValues == null)
            {
                CharValues = new Dictionary<char, int>();
                CharValues.Add('I', 1);
                CharValues.Add('V', 5);
                CharValues.Add('X', 10);
                CharValues.Add('L', 50);
                CharValues.Add('C', 100);
                CharValues.Add('D', 500);
                CharValues.Add('M', 1000);
            }

            if (roman.Length == 0) return 0;
            roman = roman.ToUpper();

            // See if the number begins with (.
            if (roman[0] == '(')
            {
                // Find the closing parenthesis.
                int pos = roman.LastIndexOf(')');

                // Get the value inside the parentheses.
                string part1 = roman.Substring(1, pos - 1);
                string part2 = roman.Substring(pos + 1);
                return 1000 * RomanToArabic(part1) + RomanToArabic(part2);
            }

            // The number doesn't begin with (.
            // Convert the letters' values.
            int total = 0;
            int last_value = 0;
            for (int i = roman.Length - 1; i >= 0; i--)
            {
                int new_value = CharValues[roman[i]];

                // See if we should add or subtract.
                if (new_value < last_value)
                    total -= new_value;
                else
                {
                    total += new_value;
                    last_value = new_value;
                }
            }

            // Return the result.
            return total;
        }
        // Convert Roman numerals to an integer.
        public string ArabicToRoman(int arabic)
        {
            // See if it's >= 4000.
            if (arabic >= 4000)
            {
                // Use parentheses.
                int thou = arabic / 1000;
                arabic %= 1000;
                return "(" + ArabicToRoman(thou) + ")" +
                    ArabicToRoman(arabic);
            }

            // Otherwise process the letters.
            string result = "";

            // Pull out thousands.
            int num;
            num = arabic / 1000;
            result += ThouLetters[num];
            arabic %= 1000;

            // Handle hundreds.
            num = arabic / 100;
            result += HundLetters[num];
            arabic %= 100;

            // Handle tens.
            num = arabic / 10;
            result += TensLetters[num];
            arabic %= 10;

            // Handle ones.
            result += OnesLetters[arabic];

            return result;
        }
        public static string IndexToColumn(int index)
        {
            if (index <= 0)
                throw new IndexOutOfRangeException("index must be a positive number");

            if (index <= ColumnBase)
                return Digits[index - 1].ToString();

            var sb = new StringBuilder().Append(' ', DigitMax);
            var current = index;
            var offset = DigitMax;
            while (current > 0)
            {
                sb[--offset] = Digits[--current % ColumnBase];
                current /= ColumnBase;
            }
            return sb.ToString(offset, DigitMax - offset);
        }

        public static int ColumnToIndex(string s)
        {
            // 27= AA = pow(26, i=1) + p=0 + pow(26, i=0) + p=0, p is zero based index of Digits
            // 28= AB = pow(26, i=1) + p=1 + pow(26,i=0) + p=0, i is zero based index of char string

            int index = 0;

            for (int i = s.Count<char>() - 1; i >= 0; i--)
            {
                index += (int)Math.Pow(26, i) + Digits.IndexOf(s[i]);

            }

            return index;

        }
        private void CheckedListBoxBlock_ItemCheck(object sender, ItemCheckEventArgs e)
        {
            if (e.CurrentValue == CheckState.Checked)
                iBlockNotation = e.Index;
        }

        private void CheckedListBoxPlot_ItemCheck(object sender, ItemCheckEventArgs e)
        {
            if (e.CurrentValue == CheckState.Checked)
                iPlotNotation = e.Index;
        }

        private void BtnNewBlock_Click(object sender, EventArgs e)
        {
            nBlock++;
            if (iBlockNotation == 0)// Block in Roman Numerals
                textBoxBlock.Text = ArabicToRoman(nBlock);
            else if (iBlockNotation == 1)// Block in letters
                textBoxBlock.Text = IndexToColumn(nBlock);
            else// Block in Arabic Numeral;
                textBoxBlock.Text = nBlock.ToString();
            textBoxBlock.Update();
        }

        private void BtnNewPlot_Click(object sender, EventArgs e)
        {
            nPlot++;
            if (iPlotNotation == 0)// Block in Roman Numerals
                textBoxPlot.Text = ArabicToRoman(nPlot);
            else if (iPlotNotation == 1)// Block in letters
                textBoxPlot.Text = IndexToColumn(nPlot);
            else// Block in Arabic Numeral;
                textBoxPlot.Text = nPlot.ToString();
            //   btnNewPlot.Enabled = false;h
            if (chkBoxRepeatHeader.Checked)
                Header();// add  two rows and write header
            textBoxPlot.Update();
        }


        private void CheckBoxAnnotateLots_CheckedChanged(object sender, EventArgs e)
        {
            checkedListBoxPlot.Enabled = checkBoxAnnotateLots.CheckState == CheckState.Checked;
            checkedListBoxBlock.Enabled = checkBoxAnnotateLots.CheckState == CheckState.Checked; ;
        }

        private void CheckBoxVergePlots_CheckedChanged(object sender, EventArgs e)
        {
            textBoxVergeGap.Enabled = checkBoxVergePlots.Checked;
        }

        private void Adjust()
        {
            DataGridView dg = dataGridView1;
            string firstPoint = "";
            string secondPoint = "";
            double X, Y;
            double errorX, errorY;

            int iStart, iEnd, iRowIndex = 0;
            //           while (RowIsEmpty(iRowIndex++));
            //           iRowIndex--;// required adjustment
            do
            {
                iRowIndex = iRowIndex == 0 ? 0 : iRowIndex + 1;
                if (NextStartRow(ref iRowIndex) == -1)
                {
                    dataGridView1.Update();
                    return;
                }
                else
                    iStart = iRowIndex;


                // while (RowIsEmpty(iRowIndex++));
                firstPoint = dg.Rows[iRowIndex].Cells[0].Value.ToString();
                do
                {


                    if (iRowIndex == dataGridView1.Rows.Count - 1 || iRowIndex == dg.RowCount - 1)
                    {
                        dataGridView1.Update();
                        return;
                    }

                    secondPoint = dg.Rows[++iRowIndex].Cells[0].Value.ToString();
                    iEnd = iRowIndex;
                }
                while (firstPoint != secondPoint);
                // adjust segment
                errorX = Convert.ToDouble(dg.Rows[iStart].Cells[4].Value) - Convert.ToDouble(dg.Rows[iEnd].Cells[4].Value);
                errorY = Convert.ToDouble(dg.Rows[iStart].Cells[3].Value) - Convert.ToDouble(dg.Rows[iEnd].Cells[3].Value);
                // adjust X;
                for (int j = iStart; j <= iEnd; j++)
                {
                    Y = Convert.ToDouble(dg.Rows[j].Cells[3].Value);
                    X = Convert.ToDouble(dg.Rows[j].Cells[4].Value);
                    Y += (errorY / (float)(iEnd - iStart)) * (float)(j - iStart);
                    X += (errorX / (float)(iEnd - iStart)) * (float)(j - iStart);
                    dg.Rows[j].Cells[3].Value = Math.Round(Y, 4).ToString();
                    dg.Rows[j].Cells[4].Value = Math.Round(X, 4).ToString();
                }
                DoBackCompute(iStart, iEnd);// do back computation
            } while (dg.RowCount != iRowIndex);
            dataGridView1.Update();


        }

        private void BtnAdjust_Click(object sender, EventArgs e)
        {
            Adjust();
        }

        private void DataGridView1_RowLeave(object sender, DataGridViewCellEventArgs e)
        {
            dataGridView1.Update();
        }

        private void DataGridView1_KeyDown(object sender, KeyEventArgs e)
        {
            //      if (!dataGridView1.Focused)
            //          return;
            
            if(autoEvent)
                return;
            DataGridViewRow drc = dataGridView1.CurrentRow;

            if (e.KeyCode == Keys.F2)
            {
                if (dataGridView1.CurrentRow.Index == 0)
                    return;
                if (dataGridView1.CurrentCell.ColumnIndex != 0)
                    return;


                DataGridViewRow dr;

                for (int r = dataGridView1.CurrentRow.Index - 1; r >= 0; r--)
                {
                    dr = dataGridView1.Rows[r];
                    if (dr.Cells[0].Value.ToString() == drc.Cells[0].Value.ToString())
                    {
                        if (dr.Cells[3].Value != null)
                            drc.Cells[3].Value = dr.Cells[3].Value;
                        if (dr.Cells[4].Value != null)
                            drc.Cells[4].Value = dr.Cells[4].Value;
                        if (dr.Cells[5].Value != null)
                            drc.Cells[5].Value = dr.Cells[5].Value;
                        if (dr.Cells[6].Value != null)
                            drc.Cells[6].Value = dr.Cells[6].Value;
                        if (dr.Cells[7].Value != null)
                            drc.Cells[7].Value = dr.Cells[7].Value;
                        dataGridView1.Update();
                      //  autoPopulateEvent = !autoPopulateEvent;

                        return;
                    }
                }

            }

            if (e.KeyCode == Keys.Down)
            {
                if (dataGridView1.CurrentCell.ColumnIndex == 6)
                {
                    if (string.IsNullOrWhiteSpace(dataGridView1.CurrentCell.Value.ToString()))
                        return;
                    dataGridView1.Rows[dataGridView1.CurrentRow.Index + 1].Cells[6].Value = dataGridView1.CurrentCell.Value;
                    dataGridView1.CurrentCell.Value = "";
                    return;
                }

                e.SuppressKeyPress = false;
                return;
            }
            else if (e.KeyCode == Keys.Up)
            {
                if (dataGridView1.CurrentCell.ColumnIndex == 6)
                {
                    if(string.IsNullOrWhiteSpace(dataGridView1.CurrentCell.Value.ToString()))
                        return;
                    dataGridView1.Rows[dataGridView1.CurrentRow.Index - 1].Cells[6].Value = dataGridView1.CurrentCell.Value;
                    dataGridView1.CurrentCell.Value = "";
                    return;
                }

                e.SuppressKeyPress = false;
                return;
            }
            else if ((e.KeyCode >= Keys.A) || (e.KeyCode <= Keys.Z))
            {
                int dc = dataGridView1.CurrentCell.ColumnIndex;
                if (dc == 6 && chkEditComment.Checked)
                {
                    e.SuppressKeyPress = true;
                    return;
                }
            }
            else if ((e.KeyCode < Keys.D0 || e.KeyCode > Keys.D9) || (e.KeyCode < Keys.NumPad0 || e.KeyCode > Keys.NumPad9))
            {
                int dc = dataGridView1.CurrentCell.ColumnIndex;
                if (dc == 6)
                {
                    e.SuppressKeyPress = false;
                    return;
                }
            }
            else if (e.KeyCode != Keys.Back)// Determine whether the keystroke is a backspace. 
            {
                int dc = dataGridView1.CurrentCell.ColumnIndex;
                if (dc == 6)
                {
                    e.SuppressKeyPress = false;
                    return;
                }
            }
            else if (Control.ModifierKeys == Keys.Shift)  //If shift key was pressed, it's not a number.             
            {
                int dc = dataGridView1.CurrentCell.ColumnIndex;
                if (mouseButtons == MouseButtons.Left)
                {
                    autoEvent = true;
                    e.SuppressKeyPress = true;
                    return;
                }
                if ( mouseButtons == MouseButtons.Right)
                {
                    rowIndexDestination = dataGridView1.CurrentRow.Index;
                    return;
                }
            }

        }
        private void DataGridView1_MouseDown(object sender, MouseEventArgs e)
        {
            if (SwapOn)
            {
                if(childForm != null)
                {
                    childForm.Focus();
                }
            }

            mouseButtons = e.Button;
            if (mouseButtons == MouseButtons.Left)
            {
                autoEvent = true;
                return;
            }

            if(dataGridView1.CurrentRow.Selected == true)
                foreach (DataGridViewCell c in dataGridView1.CurrentRow.Cells)
                    c.Selected = true;

        }

        private void DataGridView1_MouseUp(object sender, MouseEventArgs e)
        {
            mouseButtons = e.Button;
            if (mouseButtons == MouseButtons.Left)
            {
                autoEvent = false;
                return;
            }

        }
        private void DataGridView1_CellValueChanged(object sender, DataGridViewCellEventArgs e)
        {
            if (dataGridView1.IsCurrentCellDirty)
            {
                dataGridView1.CommitEdit(DataGridViewDataErrorContexts.Commit);
            }

        }
        private void DataGridView1_CellEnter(object sender, DataGridViewCellEventArgs e)
        {
            txtSpoken = "";
            autoEvent = false;
        }

        private void DataGridView1_CurrentCellDirtyStateChanged(object sender, EventArgs e)
        {
            if (dataGridView1.IsCurrentCellDirty)
            {
                dataGridView1.CommitEdit(DataGridViewDataErrorContexts.Commit);
            }
        }
        private void DataGridView1_RowPostPaint(object sender, DataGridViewRowPostPaintEventArgs e)
        {
            if (!chkShowRowNumbers.Checked)
                return;
            using (SolidBrush b = new SolidBrush(dataGridView1.RowHeadersDefaultCellStyle.ForeColor))
            {
                e.Graphics.DrawString((e.RowIndex + 1).ToString(), e.InheritedRowStyle.Font, b, e.RowBounds.Location.X + 10, e.RowBounds.Location.Y + 4);
            }
            //dataGridView1.AutoResizeRowHeadersWidth(DataGridViewRowHeadersWidthSizeMode.AutoSizeToAllHeaders);
        }

        private void ChkShowRowNumbers_CheckedChanged(object sender, EventArgs e)
        {
            dataGridView1.Invalidate();
        }

        private void DataGridView1_EditingControlShowing(object sender, DataGridViewEditingControlShowingEventArgs e)
        {
            if (e.Control is DataGridViewTextBoxEditingControl)
            {
                DataGridViewTextBoxEditingControl tb = e.Control as DataGridViewTextBoxEditingControl;
                tb.KeyDown -= DataGridView1_KeyDown;
                tb.KeyDown += DataGridView1_KeyDown;
            }

        }

        private void DataGridView1_UserDeletingRow(object sender, DataGridViewRowCancelEventArgs e)
        {
            {
                DataGridViewRow startingBalanceRow = dataGridView1.Rows[0];

                // Check if the Starting Balance row is included in the selected rows 
                if (dataGridView1.SelectedRows.Contains(startingBalanceRow))
                {
                    // Do not allow the user to delete the Starting Balance row.
                    MessageBox.Show("Cannot delete Starting Balance row!");

                    // Cancel the deletion if the Starting Balance row is included.
                    e.Cancel = true;
                }
            }
        }

        private void DataGridView1_RowEnter(object sender, DataGridViewCellEventArgs e)
        {

            if ((e.RowIndex % 2 == 0))
            {
                for (int i = 0; i < dataGridView1.Rows[e.RowIndex].Cells.Count; i++)
                {
                    if(RowIsEmpty(e.RowIndex))
                        dataGridView1[i, e.RowIndex].Value = "";
                   dataGridView1[i, e.RowIndex].Style.ForeColor = Color.Red;

                }

                if (!RowIsEmpty(e.RowIndex))
                {
                    if (dataGridView1[0, e.RowIndex].Value.ToString().Equals("PointID"))
                        for (int i = 0; i < dataGridView1.Rows[e.RowIndex].Cells.Count; i++)
                        {
                            if (RowIsEmpty(e.RowIndex))
                                dataGridView1[i, e.RowIndex].Value = "";
                            dataGridView1[i, e.RowIndex].Style.ForeColor = Color.Black;
                        }
                }
            }
            else
            {
                for (int i = 0; i < dataGridView1.Rows[e.RowIndex].Cells.Count; i++)
                {
                    if (RowIsEmpty(e.RowIndex))
                        dataGridView1[i, e.RowIndex].Value = "";
                    dataGridView1[i, e.RowIndex].Style.ForeColor = Color.Black;
                }

            }


        }

        private void DataGridView1_CellLeave(object sender, DataGridViewCellEventArgs e)
        {

            if(autoEvent)
                return;
            if (e.ColumnIndex != 0)
                return;
            DataGridViewRow drc = dataGridView1.CurrentRow;

            DataGridViewRow dr;
            int nrs = 0;
            for (int r = dataGridView1.CurrentRow.Index - 1; r >= 0; r--)
            {
                dr = dataGridView1.Rows[r];
                nrs++;

                if (dr.Cells[0].Value.ToString() == drc.Cells[0].Value.ToString())
                {
                    if (dr.Cells[3].Value != null)
                        drc.Cells[3].Value = dr.Cells[3].Value;
                    if (dr.Cells[4].Value != null)
                        drc.Cells[4].Value = dr.Cells[4].Value;

                    if (dataGridView1.CurrentRow.Index == dataGridView1.Rows.Count - 1)
                        dataGridView1.Rows.Add(1);

                    dataGridView1.Update();
                    break;
                }
            }
            autoEvent = !autoEvent;

        }

        private void SearchXY_Click(object sender, EventArgs e)
        {
            var s = dataGridView1.CurrentRow.Cells["PointID"].Value;
            if (s != null)
                ChechkPoint(s.ToString());

        }

        private void TextBoxPlot_TextChanged(object sender, EventArgs e)
        {
           // nPlot = Convert.ToInt32(textBoxPlot.Text);

        }

        private void TextBoxBlock_TextChanged(object sender, EventArgs e)
        {
         //   nBlock = Convert.ToInt32(textBoxBlock.Text);
         /*
            if (iBlockNotation == 0)// Block in Roman Numerals
                nBlock = RomanToArabic(textBoxBlock.Text);
            else if (iBlockNotation == 1)// Block in letters
                nBlock = ColumnToIndex(textBoxBlock.Text);
            else// Block in Arabic Numeral;
                nBlock = Convert.ToInt32(textBoxBlock.Text);
            */
        }

        private bool SkipPointRow(int RowIndex)
        {// returns true if the point column with RowIndex is Empty or null
            var s = dataGridView1[0, RowIndex].Value;
            string str = s.ToString();
            if (str == "")
                return true;

            if (str == "PointID")
                return true;

            if (s == null)
                return true;
            return false;
        }

        private bool RowIsEmpty(int RowIndex)
        {// returns true if the row with RowIndex is Empty
            for (int i = 0; i < dataGridView1.ColumnCount; i++)
            {
                var s = dataGridView1[i, RowIndex].Value;
                if (s == null)
                    continue;
                string str = s.ToString();
                if (str == "")
                    continue;
                return false;
            }
            return true;
        }

        private int NextStartRow(ref int iRowIndex)
        {
            while (RowIsEmpty(iRowIndex))
            {
                iRowIndex++;
                if (iRowIndex >= dataGridView1.Rows.Count)
                    return -1;
                var s = dataGridView1[0, iRowIndex].Value;
                if (s == null)
                    continue;
                String str = s.ToString();
                if (str == "PointID")
                    ++iRowIndex;
            }
            return 1;
        }

        private void ChkRecordCopy_CheckedChanged(object sender, EventArgs e)
        {
            checkBoxVergePlots.Enabled = !chkRecordCopy.Checked;
        }

        private void DataGridView1_MouseClick(object sender, MouseEventArgs e)
        {
            if (!bSelectionMode)
                return;
            if (dataGridView1.SelectedRows.Count == 1)
            {
                if (e.Button == MouseButtons.Left)
                {
                    rw = dataGridView1.SelectedRows[0];
                    rowIndexFromMouseDown = dataGridView1.SelectedRows[0].Index;
                    dataGridView1.DoDragDrop(rw, DragDropEffects.Move);
                }
            }
            else
            {
                    numberofRowstoMove = dataGridView1.SelectedRows.Count;
            }
        }

        private void DataGridView1_DragEnter(object sender, DragEventArgs e)
        {
            if (dataGridView1.SelectedRows.Count > 0)
            {
                e.Effect = DragDropEffects.Move;
            }
        }

        private void DataGridView1_DragDrop(object sender, DragEventArgs e)
        {

            int rowIndexOfItemUnderMouseToDrop;
            Point clientPoint = dataGridView1.PointToClient(new Point(e.X, e.Y));
            rowIndexOfItemUnderMouseToDrop = dataGridView1.HitTest(clientPoint.X, clientPoint.Y).RowIndex;

            if (e.Effect == DragDropEffects.Move)
            {
                dataGridView1.Rows.RemoveAt(rowIndexFromMouseDown);
                dataGridView1.Rows.Insert(rowIndexOfItemUnderMouseToDrop, numberofRowstoMove);
            }

   //         DataGridViewRow rowToMove = e.Data.GetData(
   //             typeof(DataGridViewRow)) as DataGridViewRow;
   //         dataGridView1.Rows.RemoveAt(rowIndexFromMouseDown);
   //         dataGridView1.Rows.Insert(rowIndexOfItemUnderMouseToDrop, rowToMove);
        }

        private void Button1_Click(object sender, EventArgs e)
        {
            Header();
        }

        #region _menuitems
        private void AreaToolStripMenuItem_Click(object sender, EventArgs e)
        {
            ComputeArea();

        }
        private void BearingToolStripMenuItem_Click(object sender, EventArgs e)
        {
            ComputeBearing(dataGridView1.CurrentRow);
        }

        private void XYToolStripMenuItem_Click(object sender, EventArgs e)
        {
            int sr = dataGridView1.Rows.GetFirstRow(DataGridViewElementStates.Selected) + 1;
            int er = dataGridView1.Rows.GetLastRow(DataGridViewElementStates.Selected) + 1;

            if (dataGridView1.Rows.GetRowCount(DataGridViewElementStates.Selected) > 2)
            {

                for (int i = sr + 1; i <= er; i++)
                {

                    ComputeXandY(dataGridView1.Rows[i]);

                }
            }
            else
            {
                var dr = dataGridView1.CurrentRow;
                ComputeXandY(dr);
                //ComputeXY(dr);

            }

        }
        private void RenumberPlotsToolStripMenuItem_Click(object sender, EventArgs e)
        {
            string[] ss = txtBoxNoOfPlots.Text.Split(delimiterChars);
            if (ss.Length != 0)
            {
                foreach (string s in ss)
                {
                    if (s != "0")
                        arrNoOfPlotsPerBlock.Add(s);
                }

            int jRow = 0; PlotCount = 0;

            foreach(DataGridViewRow gr in dataGridView1.Rows)
            {
                     if (gr.Cells["NotesAndComments"].ToString().Contains("Plot:"))
                                      PlotCount++;
            }
            ProgressDialog progress = new ProgressDialog(PlotCount);
            progress.Show();

            foreach (string nb in arrNoOfPlotsPerBlock)
            {
                nPlot = 0;
                do
                {
                    if (dataGridView1.Rows[jRow].Cells["NotesAndComments"].ToString().Contains("Block"))
                        {
                            string sb;
                            if (iBlockNotation == 0)// Block in Roman Numerals
                                sb = ArabicToRoman(Convert.ToInt32(nb));
                            else if (iBlockNotation == 1)// Block in letters
                                sb = IndexToColumn(Convert.ToInt32(nb));
                            else// Block in Arabic Numeral;
                                sb = nb.ToString();

                            dataGridView1.Rows[jRow].Cells["NotesAndComments"].Value = "Block: " + sb;
                       }
                    else if (dataGridView1.Rows[jRow].Cells["NotesAndComments"].ToString().Contains("Plot"))
                        {
                            string np;
                            if (iPlotNotation == 0)// Block in Roman Numerals
                                np = ArabicToRoman(nPlot);
                            else if (iPlotNotation == 1)// Block in letters
                                np = IndexToColumn(nPlot);
                            else// Block in Arabic Numeral;
                                np = nPlot.ToString();
                             nPlot++;
                           dataGridView1.Rows[jRow].Cells["NotesAndComments"].Value = "Plot: " + np;
                        }
                    jRow++;
                    progress.UpdateTrackBar(nPlot);
                } while (/*iplot < Convert.ToInt32(nb) && */jRow < dataGridView1.Rows.Count);

                    progress.Visible = false;
            }
            }
        }
        private void MoveSelectedRowsToolStripMenuItem_Click(object sender, EventArgs e)
        {
            //rowIndexDestination
                if (rowIndexDestination == -1)
                    rowIndexDestination = 0;

            int iStart = dataGridView1.Rows.GetFirstRow(DataGridViewElementStates.Selected);// + 1;
            int iEnd = dataGridView1.Rows.GetLastRow(DataGridViewElementStates.Selected);// + 1;
            SelectionMove sm = new SelectionMove();
            sm.txtFromRow.Text = iStart.ToString();
            sm.txtToRow.Text = iEnd.ToString();
            sm.txtDestinationRow.Text = rowIndexDestination.ToString();

            if (sm.ShowDialog() == DialogResult.OK)
            {
                iStart = Convert.ToInt32(sm.txtFromRow.Text.ToString());
                iEnd = Convert.ToInt32(sm.txtToRow.Text.ToString());
                rowIndexDestination = Convert.ToInt32(sm.txtDestinationRow.Text.ToString());
            }

            if (dataGridView1.SelectedRows.Count > 2)
            {

                //  dataGridView1.Rows.Insert(rowIndexDestination, dataGridView1.SelectedRows.Count);
                for (int r = iStart; r <= iEnd; r++)
                {
                    DataGridViewRow dgr = new DataGridViewRow();
                    dgr = dataGridView1.Rows[r];
                    dataGridView1.Rows.RemoveAt(r);
                    dataGridView1.Rows.Insert(rowIndexDestination++, dgr);
                }
                dataGridView1.Update();

            }
            else
            {
                {
                    int r = dataGridView1.CurrentRow.Index;
                    DataGridViewRow dgr = new DataGridViewRow();
                    dgr = dataGridView1.Rows[r];
                    dataGridView1.Rows.RemoveAt(r);
                    dataGridView1.Rows.Insert(rowIndexDestination++, dgr);

                }
            }
        }
        private void EnterCellValuetF2ToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (!cellInput.Visible)
            {
                cellInput = new CellInput(this);
                cellInput.Show();
            }
            cellInput.Visible = !cellInput.Visible;
        }
        private void GetPlanInfoToolStripMenuItem_Click(object sender, EventArgs e)
        {
            OwnerDataEntry ownerData = new OwnerDataEntry();
            if (ownerData.ShowDialog() == DialogResult.OK)
            {
                if(!string.IsNullOrWhiteSpace(ownerData.m_txtPlanNumber))
                    objectList["PlanNo"] = ownerData.m_txtPlanNumber;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtSurveyorName))
                    objectList["SurName"] = ownerData.m_txtSurveyorName;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtName))
                    objectList["TitleOfSurvey"] = ownerData.m_txtName;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtLocation))
                    objectList["Locality"] = ownerData.m_txtLocation;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtLGA))
                    objectList["LGA"] = ownerData.m_txtLGA;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtDate))
                    objectList["DateOfSurvey"] = ownerData.m_txtDate;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtScale))
                    objectList["Scale"] = ownerData.m_txtScale;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtSurveyorAdd))
                    objectList["SurveyorsAdd"] = ownerData.m_txtSurveyorAdd;
                objectList["VergePlot"] = Convert.ToString(ownerData.m_VergePlots);
                objectList["DrawRed"] = Convert.ToString(ownerData.m_RedCopyPlotting);
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtNoSegs))
                    objectList["ListDivisons"] = ownerData.m_txtNoSegs;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtOutputFolder))
                    objectList["OutputFolder"] = ownerData.m_txtOutputFolder;
                objectList["PerBlockListing"] = Convert.ToString(ownerData.m_PerBlockListing);
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtPhoneNo))
                    objectList["PhoneNo"] = ownerData.m_txtPhoneNo;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtRegistrationNo))
                    objectList["RegistrationNo"] = ownerData.m_txtRegistrationNo;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtState))
                    objectList["StateProvinceRegion"] = ownerData.m_txtState;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtBorderGap))
                    objectList["BorderGap"] = ownerData.m_txtBorderGap;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtGridY))
                    objectList["GridIntervalY"] = ownerData.m_txtGridY;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtGridX))
                    objectList["GridIntervalX"] = ownerData.m_txtGridX;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtGridX))
                    objectList["CoordinatesOrigin"] = ownerData.m_txtOrigin;
                if (!string.IsNullOrWhiteSpace(ownerData.m_txtGridX))
                    objectList["RefPlanNo"] = ownerData.m_txtRefPlanNo;
                objectList["BluePaperPrinting"] = Convert.ToString(ownerData.m_BluePaper);

                bUserSets = true;
            }
        }

        private void SettingsToolStripMenuItem_Click(object sender, EventArgs e)
        {
            //  initializeProperties();
            proform = new PropertiesForm(ref objectList);
            proform.ShowDialog();
        }
        private void TagCurrentRowToolStripMenuItem_Click(object sender, EventArgs e)
        {
            TagForm tg = new TagForm();
            if (tg.ShowDialog() == DialogResult.OK)
            {
                switch (tg.TagName)
                {
                    case "Electric Pole":
                    case "School":
                    case "Mosque":
                    case "Public Space":
                    case "Survey Beacon":
                        dataGridView1.CurrentRow.Cells["TagComments"].Value = "*Point_" + tg.TagName;
                        break;
                    case "Proposed Road":
                    case "Express Road":
                    case "Existing Road":
                    case "Concrete Drain":
                        dataGridView1.CurrentRow.Cells["TagComments"].Value = "*Line_" + tg.TagName;
                        break;
                    case "WProposed Road":
                    case "WExpress Road":
                    case "WExisting Road":
                    case "WConcrete Drain":
                        dataGridView1.CurrentRow.Cells["TagComments"].Value = "*Line_" + tg.TagName;
                        break;
                    default:
                        dataGridView1.CurrentRow.Cells["TagComments"].Value = tg.TagName;
                        break;

                }

            }


        }

        private void AddPlotToolStripMenuItem_Click(object sender, EventArgs e)
        {
            nPlot++;
            if (iPlotNotation == 0)// Block in Roman Numerals
                textBoxPlot.Text = ArabicToRoman(nPlot);
            else if (iPlotNotation == 1)// Block in letters
                textBoxPlot.Text = IndexToColumn(nPlot);
            else// Block in Arabic Numeral;
                textBoxPlot.Text = nPlot.ToString();
            //    btnNewPlot.Enabled = false;

        }

        private void NewBlockToolStripMenuItem_Click(object sender, EventArgs e)
        {
            nBlock++;
            if (iBlockNotation == 0)// Block in Roman Numerals
                textBoxBlock.Text = ArabicToRoman(nBlock);
            else if (iBlockNotation == 1)// Block in letters
                textBoxBlock.Text = IndexToColumn(nBlock);
            else// Block in Arabic Numeral;
                textBoxBlock.Text = nBlock.ToString();


        }

        private void AddNotesToolStripMenuItem_Click(object sender, EventArgs e)
        {
            NotePad np = new NotePad();
            if(np.ShowDialog() == DialogResult.OK)
            {
                NotesOnPlan = np.m_strNotes;
            }
        }
        private void MergeFilesToolStripMenuItem_Click(object sender, EventArgs e)
        {
            MergingcsvFile();
        }
        private void SwapSelectedColumnsToolStripMenuItem_Click(object sender, EventArgs e)
        {
            swapForm = new SwapForm(this);
            swapForm.OnChildMessage += FaR_OnSwapMessageSent;

            childForm = swapForm;
            SwapOn = true;

            if (dataGridView1.SelectedRows.Count > 2)
            {

                int iStart = dataGridView1.Rows.GetFirstRow(DataGridViewElementStates.Selected);;
                int iEnd = dataGridView1.Rows.GetLastRow(DataGridViewElementStates.Selected);
                swapForm.textBoxColumn1.Text = "Northing";
                swapForm.textBoxColumn2.Text = "Easting";
                swapForm.textBoxFirstRow.Text = iStart.ToString();
                swapForm.textBoxLastRow.Text = iEnd.ToString();
            }
            DialogResult swresult = swapForm.ShowDialog(this);

            #region commented
             /*
            if (swresult == DialogResult.OK )
            {
                DataGridViewRow row = null;

                int iStart = dataGridView1.Rows.GetFirstRow(DataGridViewElementStates.Selected);// + 1;
                int iEnd = dataGridView1.Rows.GetLastRow(DataGridViewElementStates.Selected);// + 1;
                string strCol1 = swapForm.textBoxColumn1.Text.ToString();
                string strCol2 = swapForm.textBoxColumn2.Text.ToString();
                iStart = Convert.ToInt32(swapForm.textBoxFirstRow.Text.ToString());
                iEnd = Convert.ToInt32(swapForm.textBoxLastRow.Text.ToString());

                if (dataGridView1.SelectedRows.Count > 2)
                {
                    for (int i = iStart; i <= iEnd; i++)// each (DataGridViewRow r in dataGridView1.Rows.selected)
                    {
                        row = dataGridView1.Rows[i];
                        object tmp = row.Cells[strCol1].Value;
                        row.Cells[strCol1].Value = row.Cells[strCol2].Value;
                        row.Cells[strCol2].Value = tmp;

                    }

                }
                else
                {

                    for (int i = 0; i < dataGridView1.Rows.Count; i++)// each (DataGridViewRow r in dataGridView1.Rows)
                    {
                        row = dataGridView1.Rows[i];
                        object tmp = row.Cells[strCol1].Value;
                        row.Cells[strCol1].Value = row.Cells[strCol2].Value;
                        row.Cells[strCol2].Value = tmp;

                    }
                }
                autoEvent = false;

                dataGridView1.Update();

            }
            */
           #endregion

        }

        private void ClearNotesAndCommentsToolStripMenuItem_Click(object sender, EventArgs e)
        {
            autoEvent = true;
            nBlock = 1;
            nPlot = 1;
            DataGridViewRow row = null;
            int iStart = dataGridView1.Rows.GetFirstRow(DataGridViewElementStates.Selected);// + 1;
            int iEnd = dataGridView1.Rows.GetLastRow(DataGridViewElementStates.Selected);// + 1;

            if (dataGridView1.SelectedRows.Count > 2)
            {
                ProgressDialog progress = new ProgressDialog(iEnd);
                progress.Show();
                for (int i = iStart; i <= iEnd; i++)// each (DataGridViewRow r in dataGridView1.Rows)
                {
                    row = dataGridView1.Rows[i];
                    row.Cells["NotesAndComments"].Value = "";
                    progress.UpdateTrackBar(rw.Index);

                }

            }
            else
            {
                ProgressDialog progress = new ProgressDialog(dataGridView1.Rows.Count-1);
                progress.Show();

                foreach (DataGridViewRow rw in dataGridView1.Rows)// each (DataGridViewRow r in dataGridView1.Rows)
                {
                    rw.Cells["NotesAndComments"].Value = "";
                    progress.UpdateTrackBar(rw.Index);

                }
            progress.Visible = false;
            }
            autoEvent = false;

        }
        private void MergingcsvFile()
        {
            MergecsvFiles mfs = new MergecsvFiles();
            mfs.ShowDialog();
            {
                String msg = "File1: " + mfs._textBoxFile1.Text + Environment.NewLine + " will be mergeg with File2: " + Environment.NewLine + mfs._textBoxFile2.Text +
                  Environment.NewLine + " to create a new file: " + Environment.NewLine + mfs._textBoxMergedFile.Text + Environment.NewLine +
                  Environment.NewLine + "Click Ok or Cancel to Continue";
                if (MessageBox.Show(msg, "MERGING FILES", MessageBoxButtons.OKCancel, MessageBoxIcon.Information) == DialogResult.OK)
                {
                    string[] output1 = System.IO.File.ReadAllLines(mfs._textBoxFile1.Text, System.Text.Encoding.UTF8);
                    string[] columns = output1[0].Split(',');
                    int columnCount = columns.Count<string>();

                    string[] output2 = System.IO.File.ReadAllLines(mfs._textBoxFile2.Text, System.Text.Encoding.UTF8);

                    if (columnCount != 9)
                    {
                        MessageBox.Show("Imported data different column size", "File Data Warning", MessageBoxButtons.OK);
                        return;
                    }
                    if (mfs._textBoxMergedFile.Text != "")
                    {

                        System.IO.File.AppendAllLines(mfs._textBoxMergedFile.Text, output1);
                        System.IO.File.AppendAllLines(mfs._textBoxMergedFile.Text, output2);
                        MessageBox.Show(mfs._textBoxMergedFile.Text, "New File Path", MessageBoxButtons.OK);
                    }
                }
                else
                {
                    return;
                }
            }
        }
        private void ReadcsvToolStripMenuItem_Click(object sender, EventArgs e)
        {
            ReadFromCSV();
            dataGridView1.CommitEdit(DataGridViewDataErrorContexts.Commit);
        }
        private void SaveToolStripMenuItem_Click_1(object sender, EventArgs e)
        {
            SaveToCSV();
        }
        private void AboutToolStripMenuItem_Click(object sender, EventArgs e)
        {
            AboutBoxDxfWriter aboutBoxDxf = new AboutBoxDxfWriter();
            aboutBoxDxf.ShowDialog();

        }
        private void ExitToolStripMenuItem_Click(object sender, EventArgs e)
        {
            Close();
        }
        private void ToolStripMenuItem1_Click(object sender, EventArgs e)
        {
            StartSpeeh();
        }

        #endregion
        #region internal functions and methods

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

        #region speechEngine events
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


            if (type == 0)// form speech
            {
                if (strReco == "Backspace")
                {
                    if(SpeechToCell)
                    {
                        txtSpoken = dataGridView1.CurrentCell.Value.ToString();
                        if(txtSpoken.Length - 1 >= 0)
                        {
                            txtSpoken = txtSpoken.Remove(txtSpoken.Length - 1);
                            dataGridView1.CurrentCell.Value = txtSpoken.ToString();
                            dataGridView1.InvalidateCell(dataGridView1.CurrentCell);

                        }

                    }
                    else
                    {
                        if (txtSpeech.Text.Length - 1 >= 0)
                            txtSpeech.Text = txtSpeech.Text.Remove(txtSpeech.Text.Length - 1);

                    }
                }
                else
                {
                    if(SpeechToCell)
                    {
                    txtSpoken += strReco;
                    dataGridView1.CurrentCell.Value = txtSpoken.ToString();                  
                    dataGridView1.InvalidateCell(dataGridView1.CurrentCell);
                    }
                    else
                    {
                        txtSpeech.Text += strReco;

                    }

                }
            }
            else if (type == 3)
            {
                if (strReco.Equals("Exit"))
                {
                    ((SpeechRecognitionEngine)sender).RecognizeAsyncCancel();
                }

                if (strReco.Equals("WriteText"))
                {
                    SpeechToCell = false;
                }
                else if(strReco.Equals("WriteCell"))
                {
                    SpeechToCell = true;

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
                            TxtSpeech = txtSpeech.Text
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
        // Handle the SpeechRecognitionRejected event.
        static void Engine_SpeechRecognitionRejected(object sender, SpeechRecognitionRejectedEventArgs e)
        {
            string Caption = "Speech input was rejected.";
            string texts = "";
            foreach (RecognizedPhrase phrase in e.Result.Alternates)
            {
               texts +="  Rejected phrase: " + phrase.Text + ":  Confidence score: " + phrase.Confidence + Environment.NewLine;
            }
             MessageBox.Show(texts, Caption,MessageBoxButtons.OK,MessageBoxIcon.Error);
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
        #endregion
        /*
                string GetCurrentText(int normal = 0)
                {
                    string[] tempArray = txtSpoken.Lines;
                    int nLines = tempArray.Count<string>();
                    if (normal == 0)
                    {
                        // last string is current
                        if (nLines >= 1)
                            return tempArray[nLines - 1];

                    }
                    else
                    {
                        // last string is current -1 for Command
                        if (nLines >= 2)
                            return tempArray[nLines - 2];

                    }
                    return "";
                }
                */
        #endregion
        private void kicDxfWriter_FormClosing(object sender, FormClosingEventArgs e)
        {
            // unhook events
            speechRecognizer.RecognizeAsyncStop();
            // clean references
            speechRecognizer.Dispose();
        }


        public class Angle
        {
            //  ANGULARTYPES angularInput = ANGULARTYPES.ang_dms;

            //   const double PI = 3.1415926535897932384626433832795;
            const double DEGREE_TO_RADIAN = (Math.PI / 180.0);
            const double RADIAN_TO_DEGREE = (180.0 / Math.PI);
            private int minute = 0;
            private int degree = 0;
            private double second = 0;
            private double radian = 0;
            public int degreeValue = 0;
            public int minuteValue = 0;
            public double secondValue = 0;
            public double radianValue = 0;
            public string Result;
            public double degrees = 0;

            /*
            public int degree
            {
                get
                {
                    return degreeValue;
                }
                set
                {
                    degree = degreeValue;
                }
            }
            private int minuteValue = 0;
            public int minute
            {
                get
                {
                    return minuteValue;
                }
                set
                {
                    minute = minuteValue;
                }
            }
            public double second
            {
                get
                {
                    return secondValue;
                }
                set
                {
                    second = secondValue;
                }
            }

            public double radian
            {
                get
                {
                    return radianValue;
                }
                set
                {
                    radian = radianValue;
                }
            }
            */
            public Angle()
            {
                //
                // TODO: Add constructor logic here
                //
            }
            public Angle(string str)
            {
                if (str.EndsWith("dms", StringComparison.InvariantCultureIgnoreCase))
                {
                    str = str.Substring(0, str.Length - 3);
                    Ddotmstodms(str);
                }
                else if (str.EndsWith("d", StringComparison.InvariantCultureIgnoreCase))
                {
                    str = str.Substring(0, str.Length - 1);
                    Ddtodms(Convert.ToDouble(str));
                }
                else
                {
                    Atodms(str);

                }

            }

            public Angle(double r)
            {
                R2dms(r);
            }// constructor with radian argument
            ANGULARTYPES GetAngType(ref string s)
            {
                if (s[s.Length - 1] == '"')
                    return ANGULARTYPES.ang_dms;
                else
                if (s[s.Length - 1] == '°')
                    return ANGULARTYPES.ang_dd;
                else
                if (s[s.Length - 1] == 'g')
                    return ANGULARTYPES.ang_grad;
                else
                if (s[s.Length - 1] == 'r')
                    return ANGULARTYPES.ang_radian;
                return ANGULARTYPES.ang_none;

            }

            static int SepTerms(ref string strAngle, ref string[] sArray)
            {
                char[] chars = { '°', ' ', 'd', 'D', 'M', 'm', 's', 'S', 'R', 'd', 'G', 'r', '\'', '\"' };
                
                strAngle.Trim();
                sArray = strAngle.Split(chars);
                strAngle = "";
                foreach (string str in sArray)
                {
                    if (str == "")
                        continue;
                    strAngle += str;
                    strAngle += " ";
                }
                strAngle.Trim();
                sArray = strAngle.Split(chars);
                return sArray.Count() - 1;

            }

            /*        string Purge(string str)
                    {
                        angularInput = ANGULARTYPES.ang_dms;
                        string st = str;
                        if(string.IsNullOrEmpty(st))
                        {
                            st = "00 00' 0.00";
                            return st;
                        }


                        int dot, c = st[0];
                        str = "";
                        neg = 1.0f;
                        if(c == '-' || c == 'S' || c == 's' || c == 'W' || c == 'w')
                        {
                            str+="-";
                            st.Insert(0, "");
                            neg = -1.0f;
                        }
                        else if(c == '+' || c == 'N' || c == 'n' || c == 'E' || c == 'e')
                        {
                            str+="";
                            st.Insert(0,"");
                        }
                        st.Trim();	
                        dot = st.IndexOf(".");

                        int lt = st.Length;

                        bool d = false;// TRUE for dms or hms
                        int ih, ig, ir, id, idm, ids, ihm, ihs;// the presence of chars d,m,s or D, M, S or ", '
                        ANGULARTYPES at = GetAngType(ref st);
                        string[] sa = {"",""};
                        st.Trim(); lt = st.Length;

                        if (at == ANGULARTYPES.ang_none)// no unit assume dms
                            {
                                angularInput = ANGULARTYPES.ang_dms;
                                degree = minute = 0; second = 0.0;
                                int n = sepTerms(ref st, ref sa);
                                switch (n)
                                {
                                case 3:
                                    second = Convert.ToDouble(sa[2]);
                                    minute = Convert.ToInt32(sa[1]);
                                    degree = Convert.ToInt32(sa[0]);
                                    break;
                                case 2:
                                    degree = Convert.ToInt32(sa[0]);
                                    minute = Convert.ToInt32(sa[1]);
                                    break;
                                case 1:
                                    degree = Convert.ToInt32(sa[0]);
                                    break;
                                }

                            return st;
                         }

                        char[] grad = {'g','G'};
                        ig = st.IndexOfAny(grad, 0);// grad
                        char[] rad = { 'r', 'R' };
                        ir = st.IndexOfAny(rad, 0);// radian
                        char[] dgg = { 'd', 'D', '°' };
                        id = st.IndexOfAny(dgg, 0);// dms
                        string dmm = "'";
                        idm = st.IndexOfAny(dmm.ToCharArray(), 0);//minute of dms
                        string dss = "\"";
                        ids = st.IndexOfAny(dss.ToCharArray(), 0);//second of dms
                        string dhh = "hH";
                        ih = st.IndexOfAny(dhh.ToCharArray(), 0);//hour of hms
                        string dmM = "mM";
                        ihm = st.IndexOfAny(dmM.ToCharArray(), 0);//minute of hms
                        string dsS = "sS";
                        ihs = st.IndexOfAny(dsS.ToCharArray(), 0);//second of hms


                    //for grad
                        if (at == ANGULARTYPES.ang_grad)
                        {
                            st.Insert(ig," ");
                            str+=st;
                            str.Trim();
                            angularInput = ANGULARTYPES.ang_grad;
                            return str;
                        }
                    //for radian
                        if (at == ANGULARTYPES.ang_radian)
                        {
                            st.Insert(ir, " ");
                            str+=st;
                            str.Trim();
                            angularInput = ANGULARTYPES.ang_radian;
                            return str;
                        }
                    //for degree
                        if (at == ANGULARTYPES.ang_dd)
                        {
                            st.Insert(id, " ");
                            str+=st;
                            str.Trim();
                            angularInput = ANGULARTYPES.ang_dd;
                            return str;
                        }

                    // for dms
                        string degs = "";
                        string mins = "";
                        string secs = "";

                    // replace all d,m,s 	
                        if(id != -1)
                        {
                            st.Insert(id, " ");
                        d = true;
                        }

                        if(ih != -1)// unit in hms
                        {
                            st.Insert(ih, " ");
                        d = true;
                        }

                        if(idm != -1)
                        {
                        st.Insert(idm, " ");
                        d = true;
                        }
                        if(ihm != -1)
                        {
                        st.Insert(ihm, " ");
                        d = true;
                        }

                        if(ids != -1)
                        {
                        st.Insert(ids, " ");
                        d = true;
                        }
                        if(ihs != -1)
                        {
                        st.Insert(ihs, " ");
                        d = true;
                        }

                        sa = st.Split();
                        degs = sa[0];
                        mins = sa[1];
                        secs = sa[2];
                        degree = Convert.ToInt32(degs);
                        minute = Convert.ToInt32(mins);
                        second = Convert.ToDouble(secs);

                        if(d)
                        {
                            str = degs;
                            str=str + " ";
                            str= str + mins;
                            str= str + " ";
                            str= str + secs;
                            return str;
                        }

                        str ="00 00' 0.00";
                        return str;

                    }
                    */
            public void Atodms(string str)
            {
                string[] sa = { "", "" };
                //converts angle string in dms to radian and dms components
                int n = SepTerms(ref str, ref sa);
                degree = 0;
                minute = 0;
                second = 0.0;
                string[] arr = str.Split(' '); 
                if (n == 3)
                {
                    degree = Convert.ToInt32(arr[0].ToString());
                    minute = Convert.ToInt32(arr[1].ToString());
                    second = Convert.ToDouble(arr[2].ToString());
                }
                else if (n == 2)
                {
                    degree = Convert.ToInt32(arr[0].ToString());
                    minute = Convert.ToInt32(arr[1].ToString());
                }
                else if (n == 1)
                {
                    degree = Convert.ToInt32(arr[0].ToString());
                }
                radian = (Convert.ToDouble(degree) + Convert.ToDouble(minute) / 60.0 + second / 3600.0) * DEGREE_TO_RADIAN;
                Result = degree.ToString("000°") + " " + minute.ToString("00") + "' " + second.ToString("00.00") + '"';
                degreeValue = degree;
                minuteValue = minute;
                secondValue = second;
                radianValue = radian;
                degrees = radian * RADIAN_TO_DEGREE;
            }

            public string Rtodms(double rad)
            {

                R2dms(rad);
                Result = degree.ToString("000°") + " " + minute.ToString("00") + "' " + second.ToString("00.00") + '"';
                return Result;

            }// converts radians to dms as string

            private void R2dms(double rad)
            {

                double de, mi, r = rad;// duplicate
                degrees = r = r * RADIAN_TO_DEGREE;// convert to whole degrees
                radian = rad;

                r = Math.Abs(r);// change to +ve
                de = Math.Truncate(r);

                mi = Math.Truncate((r - de) * 60.0);// rest part in radian convert to minutes

                second = (60.0 * ((r - de) * 60.0 - mi));// rest as second
                degree = Convert.ToInt16(de);
                minute = Convert.ToInt16(mi);

                if ((minute == 60) && (second == 0.0))
                {
                    degree++;
                    minute = 0;
                }


                if (minute >= 59.0)
                {
                    if (second >= 59.0)
                    {
                        second = 0.0;
                        minute = 0;
                        degree++;
                    }
                }
                else if (minute < 59.0)
                {
                    if (second > 59.0)
                    {
                        second = 0.0;
                        minute++;
                    }
                }

                degreeValue = degree;
                minuteValue = minute;
                secondValue = second;
                radianValue = radian;
                Result = degree.ToString("000°") + " " + minute.ToString("00") + "' " + second.ToString("00.00") + '"';

            }// converts radians to dms as string
            private void Ddtodms(double degrees)
            {// convert decimal degrees to dms

                double de, mi, m, r;// duplicate
                double neg = degrees < 0.0 ? -1.0 : 1.0;
                r = degrees;

                r = Math.Abs(r);// change to +ve
                de = Math.Floor(r);// take whole number as degree
                m = (r - de) * 60.0; // convert to minutes
                mi = Math.Floor(m);// change integer part of minutes
                second = (m - mi) * 60.0;// rest as second
                degree = (int)de;
                minute = (int)mi;

                if ((minute == 60) && (second == 0.0))
                {
                    degree++;
                    minute = 0;
                }


                if (minute >= 59.0)
                {
                    if (second >= 59.0)
                    {
                        second = 0.0;
                        minute = 0;
                        degree++;
                    }
                }
                else if (minute < 59.0)
                {
                    if (second > 59.0)
                    {
                        second = 0.0;
                        minute++;
                    }
                }


                radian = (Convert.ToDouble(degree) + Convert.ToDouble(minute) / 60.0 + second / 3600.0) * DEGREE_TO_RADIAN;
                Result = degree.ToString("000°") + " " + minute.ToString("00") + "' " + second.ToString("00.00") + '"';
                degreeValue = degree;
                minuteValue = minute;
                secondValue = second;
                radianValue = radian;
            }
            private void Ddotmstodms(string degrees)
            {// convert degreedotms to dms
                int i = degrees.IndexOf('.');
                degrees.Insert(i + 2, " ");
                string[] arr = degrees.Split(' ', '.');

                degree = (int)Convert.ToDouble(arr[0]);
                minute = (int)Convert.ToDouble(arr[1]);
                second = Convert.ToDouble(arr[0]);


                radian = (Convert.ToDouble(degree) + Convert.ToDouble(minute) / 60.0 + second / 3600.0) * DEGREE_TO_RADIAN;
                Result = degree.ToString("000°") + " " + minute.ToString("00") + "' " + second.ToString("00.00") + '"';
                degreeValue = degree;
                minuteValue = minute;
                secondValue = second;
                radianValue = radian;
            }

        }
        public class Geometrical
        {
            //     const double PI = 3.1415926535897932384626433832795;
            const double DEGREE_TO_RADIAN = (Math.PI / 180.0);
            const double RADIAN_TO_DEGREE = (180.0 / Math.PI);
            public Geometrical()
            {
            }

            //compute bearing from x1, y1, x2, y2
            public double BearingFromXY(double x1, double y1, double x2, double y2)
            {
                double dx, dy, rd;
                dx = x2 - x1;
                dy = y2 - y1;
                rd = Math.Atan(dx / dy);

// convert to wcb
                if (dy > 0.0) // upper quadrant
                {
                    if (dx == 0.0)// on point x=0
                        return 0.0;
                    else if (dx > 0.0)//Q1 or upper right
                        return rd;
                    else if (dx < 0.0)// Q4 or upper left
                        return 2.0 * Math.PI + rd;
                }
                else if (dy == 0.0)// on the y = 0
                {
                    if (dx == 0.0)// centre
                        return 0.0;
                    else if (dx > 0.0)// right of x
                        return 0.5 * Math.PI;
                    else if (dx < 0.0)// left of x
                        return 1.5 * Math.PI;
                }
                else // if(dy < 0.0) or lower quadrant
                {
                    if (dx == 0.0)
                        return Math.PI;
                    else if (dx > 0.0)
                        return Math.PI + rd;
                    else if (dx < 0.0)
                        return Math.PI + rd;
                }
                return 0;
            }
            public double DistanceFromXY(double x1, double y1, double x2, double y2)
            {
                return Math.Sqrt(Math.Pow(x2 - x1, 2.0) + Math.Pow(y2 - y1, 2.0));
            }
            /*
            public double Area(object table, int FroRow, int ToRow, int ycol, int xcol)
            {
                // computes area of tabular coordinates
                // from FroRow to ToRow
                // x-coordinate column xcol
                // y-coordinate column ycol

                DataGridView grid = (DataGridView)table;
                double area, a1, a2;
                a1 = Convert.ToDouble(grid.Rows[ToRow].Cells[xcol].Value) * Convert.ToDouble(grid.Rows[FroRow].Cells[ycol].Value);
                a2 = Convert.ToDouble(grid.Rows[ToRow].Cells[ycol].Value) * Convert.ToDouble(grid.Rows[FroRow].Cells[xcol].Value);
                area = (a1 - a2) / 2.0;
                for (int j = FroRow; j < ToRow; j++)
                {
                    a1 = Convert.ToDouble(grid.Rows[j].Cells[xcol].Value) * Convert.ToDouble(grid.Rows[j + 1].Cells[ycol].Value);
                    a2 = Convert.ToDouble(grid.Rows[j].Cells[ycol].Value) * Convert.ToDouble(grid.Rows[j + 1].Cells[xcol].Value);
                    area += (a1 - a2) / 2.0;
                }
                return Math.Abs(area);
            }
            */
            public double Area(object table, int FroRow, int ToRow, int ycol, int xcol)
            {
                try
                {
                    // computes area of tabular coordinates
                    // from FroRow to ToRow
                    // x-coordinate column eastings and northings
                    // y-coordinate column ycol

                    DataGridView grid = (DataGridView)table;
                    double area, a1, a2;
                    if (grid.Rows[ToRow].Cells["Easting"].Value.ToString() == "")
                        return .0;
                    if (grid.Rows[FroRow].Cells["Northing"].Value.ToString() == "")
                        return 0.0;
                    if (grid.Rows[ToRow].Cells["Northing"].Value.ToString() == "")
                        return 0.0;
                    if (grid.Rows[FroRow].Cells["Easting"].Value.ToString() == "")
                        return 0.0;

                    a1 = Convert.ToDouble(grid.Rows[ToRow].Cells["Easting"].Value.ToString()) * Convert.ToDouble(grid.Rows[FroRow].Cells["Northing"].Value.ToString());
                    a2 = Convert.ToDouble(grid.Rows[ToRow].Cells["Northing"].Value.ToString()) * Convert.ToDouble(grid.Rows[FroRow].Cells["Easting"].Value.ToString());
                    area = (a1 - a2) / 2.0;
                    for (int j = FroRow; j < ToRow; j++)
                    {
                        a1 = Convert.ToDouble(grid.Rows[j].Cells["Easting"].Value.ToString()) * Convert.ToDouble(grid.Rows[j + 1].Cells["Northing"].Value.ToString());
                        a2 = Convert.ToDouble(grid.Rows[j].Cells["Northing"].Value.ToString()) * Convert.ToDouble(grid.Rows[j + 1].Cells["Easting"].Value.ToString());
                        area += (a1 - a2) / 2.0;
                    }
                    return Math.Abs(area);

                }
                catch
                {
                    String st = "Computation error, zero(0.0) returned! Press\n Retry OK To continue";
                    DialogResult result = MessageBox.Show(st, "WRITING AUTOCAD DXF FILE", MessageBoxButtons.OK);
                    return 0.0;
                }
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
} 
    
