using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace MW5.ContourPlugin
{

    public partial class AlertForm : Form
    {
        public AlertForm()
        {
            InitializeComponent();
        }

    #region EVENTS
        public event EventHandler<EventArgs> Canceled;
        private void buttonCancel_Click(object sender, EventArgs e)
        {
            EventHandler<EventArgs> ea = Canceled;
            if (ea != null)
                ea(this, e);
        }

    #endregion
        public string Message
        {
            set { labelMessage.Text = value; } 
        }

        public int ProgressValue
        {
            set { progressBar1.Value = value; }
        }

        private void labelMessage_Click(object sender, EventArgs e)
        {

        }

        
    }
}
