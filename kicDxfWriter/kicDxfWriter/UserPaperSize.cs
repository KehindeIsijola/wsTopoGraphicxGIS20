using System;
using System.Windows.Forms;

namespace kicDxfDoc
{
    public partial class UserPaperSize : Form
    {
        public int pwidth, pheight;
        public UserPaperSize(int w, int l)
        {
            InitializeComponent();
            txtPaperLength.Text = l.ToString();
            txtPaperWidth.Text = w.ToString();
        }


        private void txtPaperWidth_KeyPress(object sender, KeyPressEventArgs e)
        {// numbers only
            if (!char.IsControl(e.KeyChar) && !char.IsDigit(e.KeyChar) && (e.KeyChar != '.') && (e.KeyChar != '-'))
            {
                e.Handled = true;
            }

        }

        private void btnOk_Click(object sender, EventArgs e)
        {
            pwidth = Convert.ToInt32(txtPaperWidth.Text);
            pheight = Convert.ToInt32(txtPaperLength.Text);
        }

        private void txtPaperLength_KeyPress(object sender, KeyPressEventArgs e)
        {// numbers only
            if (!char.IsControl(e.KeyChar) && !char.IsDigit(e.KeyChar) && (e.KeyChar != '.') && (e.KeyChar != '-'))
            {
                e.Handled = true;
            }

        }
    }
}
