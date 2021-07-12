using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Windows.Forms;
using System.Collections;
using System.IO;

namespace MW5.TopoGISPlugin
{

    /// <summary>
    ///     The menu listener.
    /// </summary>
    public partial class DataInput : Form
    {
        private System.Windows.Forms.DataGridViewTextBoxColumn Column1;
        private System.Windows.Forms.DataGridViewTextBoxColumn Column2;
        private System.Windows.Forms.DataGridViewTextBoxColumn Column3;
        private System.Windows.Forms.DataGridViewTextBoxColumn Column4;
        private System.Windows.Forms.DataGridViewTextBoxColumn Column5;
        private System.Windows.Forms.Button button1;
        private System.Windows.Forms.Button button2;
        public System.Windows.Forms.DataGridView dataGridView1;
        public ListBox listBox1;
        private Label label1;
        private Button button3;


        private MenuListener pParent = null;

        public DataInput()
        {
            InitializeComponent();
            
        }

        public DataInput(Object parent)
        {
            InitializeComponent();
            pParent = (MenuListener)parent;
        }
         private void DataInput_Load(object sender, EventArgs e)
         {
         }

        private void button1_Click(object sender, EventArgs e)
        {
        }
        private void button2_Click(object sender, EventArgs e)
        {
            pParent.Plot();
        }
        private void button3_Click(object sender, EventArgs e)
        {
            OpenFileDialog openShapeDialog = new OpenFileDialog(); //not necessary if you drag/dropped an OpenFileDialog from the Toolbox
            openShapeDialog.Filter = "All Files (*.*)|*.*|Text Files (*.csv)|";
            openShapeDialog.InitialDirectory = Environment.GetFolderPath(System.Environment.SpecialFolder.MyDocuments) + "\\TopoGraphicxGIS";
            openShapeDialog.FilterIndex = 2;
            openShapeDialog.CheckFileExists = false;

            if (openShapeDialog.ShowDialog() == DialogResult.OK)
            {

                string ext = Path.GetExtension(openShapeDialog.FileName);
                if (ext.Contains(".txt"))
                    pParent.readlegacyfile(openShapeDialog.FileName);
                else if (ext.Contains(".csv"))
                    pParent.readfromcsv(openShapeDialog.FileName);
                else if (ext.Contains(".tcsv"))
                    pParent.readfromcsv(openShapeDialog.FileName);
            }

        }

         private void dataGridView1_MouseMove(object sender, EventArgs e)
        {
             button2.Text = "PlotAll";
             if (dataGridView1.SelectedRows.Count > 1)
                 button2.Text = "PlotSelected";
        }
         private void dataGridView1_SelectionChanged(object sender, EventArgs e)
         {
             button2.Text = "PlotAll";
             if (dataGridView1.SelectedRows.Count > 1)
                 button2.Text = "PlotSelected";
         }
         private void DataInput_FormClosing(object sender, FormClosingEventArgs e)
         {
             e.Cancel = true;
         }

         private void DataInput_VisibleChanged(object sender, EventArgs e)
         {
                 pParent.uplb();

         }

         #region Windows Form Designer generated code

         /// <summary>
         /// Required method for Designer support - do not modify
         /// the contents of this method with the code editor.
         /// </summary>
         private void InitializeComponent()
         {
            System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle1 = new System.Windows.Forms.DataGridViewCellStyle();
            this.dataGridView1 = new System.Windows.Forms.DataGridView();
            this.Column1 = new System.Windows.Forms.DataGridViewTextBoxColumn();
            this.Column2 = new System.Windows.Forms.DataGridViewTextBoxColumn();
            this.Column3 = new System.Windows.Forms.DataGridViewTextBoxColumn();
            this.Column4 = new System.Windows.Forms.DataGridViewTextBoxColumn();
            this.Column5 = new System.Windows.Forms.DataGridViewTextBoxColumn();
            this.button1 = new System.Windows.Forms.Button();
            this.button2 = new System.Windows.Forms.Button();
            this.listBox1 = new System.Windows.Forms.ListBox();
            this.label1 = new System.Windows.Forms.Label();
            this.button3 = new System.Windows.Forms.Button();
            ((System.ComponentModel.ISupportInitialize)(this.dataGridView1)).BeginInit();
            this.SuspendLayout();
            // 
            // dataGridView1
            // 
            dataGridViewCellStyle1.BackColor = System.Drawing.Color.PaleGreen;
            dataGridViewCellStyle1.ForeColor = System.Drawing.Color.Black;
            this.dataGridView1.AlternatingRowsDefaultCellStyle = dataGridViewCellStyle1;
            this.dataGridView1.AutoSizeColumnsMode = System.Windows.Forms.DataGridViewAutoSizeColumnsMode.Fill;
            this.dataGridView1.AutoSizeRowsMode = System.Windows.Forms.DataGridViewAutoSizeRowsMode.DisplayedCells;
            this.dataGridView1.ClipboardCopyMode = System.Windows.Forms.DataGridViewClipboardCopyMode.EnableWithoutHeaderText;
            this.dataGridView1.ColumnHeadersHeightSizeMode = System.Windows.Forms.DataGridViewColumnHeadersHeightSizeMode.AutoSize;
            this.dataGridView1.Columns.AddRange(new System.Windows.Forms.DataGridViewColumn[] {
            this.Column1,
            this.Column2,
            this.Column3,
            this.Column4,
            this.Column5});
            this.dataGridView1.EditMode = System.Windows.Forms.DataGridViewEditMode.EditOnKeystroke;
            this.dataGridView1.Location = new System.Drawing.Point(12, 12);
            this.dataGridView1.Name = "dataGridView1";
            this.dataGridView1.RowTemplate.Resizable = System.Windows.Forms.DataGridViewTriState.True;
            this.dataGridView1.SelectionMode = System.Windows.Forms.DataGridViewSelectionMode.FullRowSelect;
            this.dataGridView1.Size = new System.Drawing.Size(577, 200);
            this.dataGridView1.TabIndex = 0;
            this.dataGridView1.SelectionChanged += new System.EventHandler(this.dataGridView1_SelectionChanged);
            // 
            // Column1
            // 
            this.Column1.HeaderText = "PointID";
            this.Column1.Name = "Column1";
            this.Column1.ToolTipText = "Name or identification number.";
            // 
            // Column2
            // 
            this.Column2.HeaderText = "Y";
            this.Column2.Name = "Column2";
            this.Column2.ToolTipText = "Y or northing coordinate";
            // 
            // Column3
            // 
            this.Column3.HeaderText = "X";
            this.Column3.Name = "Column3";
            this.Column3.ToolTipText = "X or easting coordinate";
            // 
            // Column4
            // 
            this.Column4.HeaderText = "BP";
            this.Column4.Name = "Column4";
            this.Column4.ToolTipText = "Can be Plot No, Block No or Area or line type";
            // 
            // Column5
            // 
            this.Column5.HeaderText = "Owner";
            this.Column5.Name = "Column5";
            this.Column5.ToolTipText = "Name or Identity of Owner";
            // 
            // button1
            // 
            this.button1.DialogResult = System.Windows.Forms.DialogResult.OK;
            this.button1.Location = new System.Drawing.Point(501, 218);
            this.button1.Name = "button1";
            this.button1.Size = new System.Drawing.Size(75, 23);
            this.button1.TabIndex = 1;
            this.button1.Text = "Append";
            this.button1.UseVisualStyleBackColor = true;
            this.button1.Click += new System.EventHandler(this.button1_Click);
            // 
            // button2
            // 
            this.button2.DialogResult = System.Windows.Forms.DialogResult.Yes;
            this.button2.Location = new System.Drawing.Point(383, 218);
            this.button2.Name = "button2";
            this.button2.Size = new System.Drawing.Size(75, 23);
            this.button2.TabIndex = 2;
            this.button2.Text = "Plot";
            this.button2.UseVisualStyleBackColor = true;
            this.button2.Click += new System.EventHandler(this.button2_Click);
            // 
            // listBox1
            // 
            this.listBox1.FormattingEnabled = true;
            this.listBox1.HorizontalScrollbar = true;
            this.listBox1.Location = new System.Drawing.Point(20, 247);
            this.listBox1.Name = "listBox1";
            this.listBox1.Size = new System.Drawing.Size(569, 108);
            this.listBox1.TabIndex = 3;
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.BackColor = System.Drawing.SystemColors.Highlight;
            this.label1.ForeColor = System.Drawing.SystemColors.InfoText;
            this.label1.Location = new System.Drawing.Point(17, 231);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(107, 13);
            this.label1.TabIndex = 4;
            this.label1.Text = "DATA PROJECTION";
            // 
            // button3
            // 
            this.button3.Location = new System.Drawing.Point(222, 217);
            this.button3.Name = "button3";
            this.button3.Size = new System.Drawing.Size(133, 23);
            this.button3.TabIndex = 5;
            this.button3.Text = "Read from CSV file";
            this.button3.UseVisualStyleBackColor = true;
            this.button3.Click += new System.EventHandler(this.button3_Click);
            // 
            // DataInput
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.AutoValidate = System.Windows.Forms.AutoValidate.Disable;
            this.ClientSize = new System.Drawing.Size(601, 365);
            this.Controls.Add(this.button3);
            this.Controls.Add(this.label1);
            this.Controls.Add(this.listBox1);
            this.Controls.Add(this.button1);
            this.Controls.Add(this.button2);
            this.Controls.Add(this.dataGridView1);
            this.HelpButton = true;
            this.Name = "DataInput";
            this.Text = "Data Input Table";
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.DataInput_FormClosing);
            this.Load += new System.EventHandler(this.DataInput_Load);
            this.VisibleChanged += new System.EventHandler(this.DataInput_VisibleChanged);
            ((System.ComponentModel.ISupportInitialize)(this.dataGridView1)).EndInit();
            this.ResumeLayout(false);
            this.PerformLayout();

         }

         #endregion




    }
    partial class DataInput
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }


    }
    public class angle
        {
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
            public angle()
            {
                //
                // TODO: Add constructor logic here
                //
            }
            public angle(string str)
            {
                atodms(str);

            }

            public angle(double r)
            {
                r2dms(r);
            }// constructor with radian argument


            public void atodms(string str)
            {
                //converts angle string in dms to radian and dms components

                string[] arr = str.Split(' ');
                degree = Convert.ToInt32(arr[0]);
                minute = Convert.ToInt32(arr[1]);
                second = Convert.ToDouble(arr[2]);
                radian = Convert.ToDouble(degree) + Convert.ToDouble(minute) / 60.0 + second / 3600.0;
                degreeValue = degree;
                minuteValue = minute;
                secondValue = second;
                radianValue = radian;
            }

            public string rtodms(double rad)
            {

                r2dms(rad);
                string result;
                
                result = degree.ToString("000°") + " " + minute.ToString("00") + "' " + second.ToString("00.00") + '"';
                return result;

            }// converts radians to dms as string

            private void r2dms(double rad)
            {

                double de, mi, r = rad;// duplicate
                r = r * RADIAN_TO_DEGREE;// convert to whole degree
                radian = rad;

                r = Math.Abs(r);// change to +ve
                de = Math.Truncate(r);

                mi = Math.Truncate((r - de) * 60.0);// rest part in radian convert to minutes

                second = (60.0 * ( (r - de) * 60.0 - mi) );// rest as second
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

            }// converts radians to dms as string
        }
    public class Geometrical
        {
       //     const double PI = 3.1415926535897932384626433832795;
            const double DEGREE_TO_RADIAN = (Math.PI / 180.0);
            const double RADIAN_TO_DEGREE = (180.0 / Math.PI);
            public Geometrical()
            {
            }
            public double BearingFromXY(double x1, double y1, double x2, double y2)
            {
                //compute bearing from x1, y1, x2, y2
                double dx, dy, rd;
                dx = x2 - x1;
                dy = y2 - y1;
                rd = 0.0;

                if (dy > 0.0) // convert to wcb
                {
                    rd = Math.Atan(dx / dy);
                    if (dx == 0.0)
                        return 0.0;
                    else if (dx > 0.0)
                        return rd;
                    else if (dx < 0.0)
                        return 2.0 * Math.PI + rd;
                }
                else if (dy == 0.0)
                {
                    if (dx == 0.0)
                        return 0.0;
                    else if (dx > 0.0)
                        return 0.5 * Math.PI;
                    else if (dx < 0.0)
                        return 1.5 * Math.PI;
                }
                else // if(dy < 0.0)
                {
                    rd = Math.Atan(dx / dy);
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
        }

}