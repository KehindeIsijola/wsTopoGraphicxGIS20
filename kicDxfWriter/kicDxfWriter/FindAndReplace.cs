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
    public partial class FindAndReplace : Form
    {
        public event EventHandler<MyEventArgs> OKButtonClick;
        public int nextSearch = 0;

        public FindAndReplace()
        {
            InitializeComponent();
        }

        private void FindAndReplace_Load(object sender, EventArgs e)
        {

        }

        private void btnReplace_Click(object sender, EventArgs e)
        {
            if (textBoxReplaceWith.Text.ToString().Length == 0)
                if(MessageBox.Show("Replace Text Box is Empty", "Warning", MessageBoxButtons.OKCancel, MessageBoxIcon.Warning) == DialogResult.Cancel)
                    return;
            try
            {
                    if (OKButtonClick != null)
                    {
                    MyEventArgs myEventArgs = new MyEventArgs
                    {

                        // Just get updated data from screen and send it to another form
                        FindText = textBoxFind.Text,
                        ReplaceText = textBoxReplaceWith.Text,
                        FindOrReplace = "R",
                        MatchWholeWord = chkMatchWholeWord.Checked,
                        CommentColumn = chkComment.Checked,
                        NextSearch = nextSearch
                    };

                        OKButtonClick(sender, myEventArgs);
                    }
            }
            catch /*(Exception ex)*/
            {
                // Perform proper exception handling
            }
        }

        private void btnSearch_Click(object sender, EventArgs e)
        {
            if (textBoxFind.Text.ToString().Length == 0)
                if (MessageBox.Show("Search Text Box is Empty", "Warning", MessageBoxButtons.OK, MessageBoxIcon.Warning) == DialogResult.OK)
                    return;
            try
            {

                if (OKButtonClick != null)
                {
                    MyEventArgs myEventArgs = new MyEventArgs
                    {

                        // Just get updated data from screen and send it to another form
                        FindText = textBoxFind.Text,
                        ReplaceText = textBoxReplaceWith.Text,
                        FindOrReplace = "S",
                        MatchWholeWord = chkMatchWholeWord.Checked,
                        CommentColumn = chkComment.Checked,
                        NextSearch = nextSearch
                    };

                    OKButtonClick(sender, myEventArgs);
                }

            }
            catch/* (Exception ex)*/
            {
                // Perform proper exception handling
            }
        }

        private void btnClose_Click(object sender, EventArgs e)
        {
                       Close();
        }

        private void btnOk_Click(object sender, EventArgs e)
        {

        }
    }


    public class MyEventArgs : EventArgs
    {
        public int NextSearch
        {
            get;
            set;
        }

        public string FindText
        {
            get;
            set;
        }

        public string ReplaceText
        {
            get;
            set;
        }

        public string FindOrReplace
        {
            get;
            set;
        }
        public bool MatchWholeWord
        {
            get;
            set;
        }
        public bool CommentColumn
        {
            get;
            set;
        }
    }
}
