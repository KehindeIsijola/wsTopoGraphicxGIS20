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
    public partial class AddingRows : Form
    {
        public AddingRows()
        {
            InitializeComponent();
        }
        private void TextBoxAddRow_KeyDown(object sender, KeyEventArgs e)
        {
            if ((char.IsNumber((char)e.KeyValue)) || e.KeyCode == Keys.Back || e.KeyCode == Keys.Delete)
            {
                e.SuppressKeyPress = false;
                return;
            }
           else if (char.IsLetter((char)e.KeyValue) || e.KeyCode == Keys.Shift)
            {
                e.SuppressKeyPress = true;
                    return;
            }

        }
    }
}
