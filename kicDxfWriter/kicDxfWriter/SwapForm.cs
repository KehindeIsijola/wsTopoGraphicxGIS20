using System;
using System.Windows.Forms;

namespace kicDxfWriter
{
    public partial class SwapForm : Form
    {
        public event EventHandler<SwapEventArgs> OnChildMessage;
        public bool fromSwap = false;
        Form parentForm = null;


        public SwapForm(Form form)
        {
            parentForm = form;
            InitializeComponent();
        }

        private void SwapForm_Load(object sender, EventArgs e)
        {

        }

        private void BtnOK_Click(object sender, EventArgs e)
        {

        }

        private void BtnSwap_Click(object sender, EventArgs e)
        {
            this.Visible = false;
            fromSwap = true;
            parentForm.Focus();
            try
            {

                if (OnChildMessage != null)
                {
                    SwapEventArgs myEventArgs = new SwapEventArgs
                    {

                        // Just get updated data from screen and send it to another form
                        SwapButton = true,
                        Column1Button = false,
                        Column2Button = false,
                        FirstRowButton = false,
                        LastRowButton = false,
                        iLastRow = 0,
                        iFirstRow = 0,
                        strColumn1 = "",
                        strColumn2 = ""
                    };

                    OnChildMessage(sender, myEventArgs);
                }

            }
            catch/* (Exception ex)*/
            {
                // Perform proper exception handling
            }

        }
        private void BtnCancel_Click(object sender, EventArgs e)
        {
            Close();
        }

        private void BtnFirstRow_Click(object sender, EventArgs e)
        {
            this.Visible = false;
             fromSwap = true;
           parentForm.Focus();
            try
            {

                if (OnChildMessage != null)
                {
                    SwapEventArgs myEventArgs = new SwapEventArgs
                    {

                        // Just get updated data from screen and send it to another form
                        SwapButton = false,
                        Column1Button = false,
                        Column2Button = false,
                        FirstRowButton = true,
                        LastRowButton = false,
                        iLastRow = 0,
                        iFirstRow = 0,
                        strColumn1 = "",
                        strColumn2 = ""
                    };

                    OnChildMessage(sender, myEventArgs);
                }

            }
            catch/* (Exception ex)*/
            {
                // Perform proper exception handling
            }


        }

        private void BtnLastRow_Click(object sender, EventArgs e)
        {
            this.Visible = false;
             fromSwap = true;
           parentForm.Focus();
            try
            {

                if (OnChildMessage != null)
                {
                    SwapEventArgs myEventArgs = new SwapEventArgs
                    {

                        // Just get updated data from screen and send it to another form
                        SwapButton = false,
                        Column1Button = false,
                        Column2Button = false,
                        FirstRowButton = false,
                        LastRowButton = true,
                        iLastRow = 0,
                        iFirstRow = 0,
                        strColumn1 = "",
                        strColumn2 = ""
                    };

                    OnChildMessage(sender, myEventArgs);
                }

            }
            catch/* (Exception ex)*/
            {
                // Perform proper exception handling
            }

        }

        private void BtnFirstColumn_Click(object sender, EventArgs e)
        {

            this.Visible = false;
             fromSwap = true;
           parentForm.Focus();
            try
            {

                    if (OnChildMessage != null)
                    {
                        SwapEventArgs myEventArgs = new SwapEventArgs
                        {

                            // Just get updated data from screen and send it to another form
                            SwapButton = false,
                            Column1Button = true,
                            Column2Button = false,
                            FirstRowButton = false,
                            LastRowButton = false,
                            iLastRow = 0,
                            iFirstRow = 0,
                            strColumn1 = "",
                            strColumn2 = ""
                        };

                        OnChildMessage(sender, myEventArgs);
                    }

            }
            catch/* (Exception ex)*/
            {
                // Perform proper exception handling
            }


       }

        private void Btn2ndColumn_Click(object sender, EventArgs e)
        {

            this.Visible = false;
            fromSwap = true;
            parentForm.Focus();
            try
            {

                if (OnChildMessage != null)
                {
                    SwapEventArgs myEventArgs = new SwapEventArgs
                    {

                        // Just get updated data from screen and send it to another form
                        SwapButton = false,
                        Column1Button = false,
                        Column2Button = true,
                        FirstRowButton = false,
                        LastRowButton = false,
                        iLastRow = 0,
                        iFirstRow = 0,
                        strColumn1 = "",
                        strColumn2 = ""
                    };

                    OnChildMessage(sender, myEventArgs);
                }

            }
            catch/* (Exception ex)*/
            {
                // Perform proper exception handling
            }


       
        }

        private void TextBoxFirstRow_TextChanged(object sender, EventArgs e)
        {
            bool yes =  !string.IsNullOrWhiteSpace(textBoxFirstRow.Text.ToString());
            btnSwap.Enabled = yes;
        }

        private void TextBoxLastRow_TextChanged(object sender, EventArgs e)
        {
            bool yes = !string.IsNullOrWhiteSpace(textBoxLastRow.Text.ToString());
            btnSwap.Enabled = yes;

        }

        private void TextBoxColumn1_TextChanged(object sender, EventArgs e)
        {
            bool yes = !string.IsNullOrWhiteSpace(textBoxColumn1.Text.ToString());
            btnSwap.Enabled = yes;

        }

        private void TextBoxColumn2_TextChanged(object sender, EventArgs e)
        {
            bool yes = !string.IsNullOrWhiteSpace(textBoxColumn2.Text.ToString());
            btnSwap.Enabled = yes;

        }

    }

    public class SwapEventArgs : EventArgs
        {
        public bool SwapButton
        {
            get;
            set;
        }
        public bool Column1Button
        {
            get;
            set;
        }

        public bool Column2Button
            {
                get;
                set;
            }
        public bool FirstRowButton
        {
            get;
            set;
        }
        public bool LastRowButton
        {
            get;
            set;
    }
        public int iLastRow
        {
            get;
            set;
        }
        public int iFirstRow
        {
            get;
            set;
        }
        public string strColumn1
        {
            get;
            set;
        }
        public string strColumn2
        {
            get;
            set;
        }


        }

}
