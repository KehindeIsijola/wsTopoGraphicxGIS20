using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace kicDxfDoc
{
    /// <summary>
    /// 
    /// </summary>
    public partial class UserPaperSize : Form
    {
        
     /// <summary>
    /// 
    /// </summary>
        public int pwidth, pheight;
        /// <summary>
        /// 
        /// </summary>
        /// <param name="w"></param>
        /// <param name="l"></param>
        public UserPaperSize(int w, int l)
        {
            InitializeComponent();
            txtPaperLength.Text = l.ToString();
            txtPaperWidth.Text = w.ToString();
            pwidth = w;
            pheight = l;
        }


        private void txtPaperWidth_KeyPress(object sender, KeyPressEventArgs e)
        {// numbers only
            if (!char.IsControl(e.KeyChar) && !char.IsDigit(e.KeyChar) && (e.KeyChar != '.') && (e.KeyChar != '-'))
            {
                e.Handled = true;
            }
            txtPaperWidth.MaxLength = 6;
        }

        private void button1_Click(object sender, EventArgs e)
        {
            pheight = Convert.ToInt32(txtPaperLength.Text);
            pwidth = Convert.ToInt32(txtPaperWidth.Text);
        }

        private void txtPaperLength_KeyPress(object sender, KeyPressEventArgs e)
        {// numbers only
            if (!char.IsControl(e.KeyChar) && !char.IsDigit(e.KeyChar) && (e.KeyChar != '.') && (e.KeyChar != '-'))
            {
                e.Handled = true;
            }
            txtPaperLength.MaxLength = 6;
        }
    }
}
