using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Diagnostics;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading;
using System.Windows.Forms;

namespace kicDxfWriter
{
    public partial class ProgressDialog : Form
    {
        public int iValue = 0;
        public int iMax = 100;
        public ProgressDialog(int nMax)
        {
            iMax = nMax;
            InitializeComponent();
        }


        private void ProgressDialog_Load(object sender, EventArgs e)
        {
            trackBar1.Minimum = 0;
            trackBar1.Maximum = iMax;
            trackBar1.Value = 0;

        }

        public void UpdateTrackBar(int Value)
        {
            double value = Convert.ToDouble(Value);
            double imax = Convert.ToDouble(iMax);
            trackBar1.Value = Value;// / iMax) * 100;
            trackBar1.Update();
            int pc = Convert.ToInt32((value / imax * 100.0));
            lblProgress.Text = "" + pc.ToString() + "% (" + Value.ToString() + " of " + iMax.ToString() + ")";
            lblProgress.Update();
            Invalidate();
            if(pc == 100)
            {
                Thread.Sleep(5000);
                Visible = false;
            }

        }

        private void ProgressDialog_FormClosed(object sender, FormClosedEventArgs e)
        {
            //Close();
        }
    }

}
