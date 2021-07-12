using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace kicDxfWriter
{
    public partial class CellInput : Form
    {
        public event EventHandler<ApplyEventArgs> OnApplyMessage;
        Form parentForm = null;
        public CellInput(Form form)
        {
            parentForm = form;
            InitializeComponent();
        }

        private void btnApply_Click(object sender, EventArgs e)
        {
            //this.Visible = false;
            parentForm.Focus();
            try
            {

                if (OnApplyMessage != null)
                {
                    ApplyEventArgs myEventArgs = new ApplyEventArgs
                    {

                        // Just get updated data from screen and send it to another form
                        strValue = txtCellValue.Text.ToString()
                    };
                   OnApplyMessage(sender, myEventArgs);
               }
            }
            catch/* (Exception ex)*/
            {
                // Perform proper exception handling
            }

        }

        private void btnOK_Click(object sender, EventArgs e)
        {
            Visible = false;
            Close();
        }

        private void label1_Click(object sender, EventArgs e)
        {

        }
    }

    public class ApplyEventArgs : EventArgs
    {
        public string strValue
        {
            get;
            set;
        }

    }
}
