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
    public partial class SelectionMove : Form
    {
        public SelectionMove()
        {
            InitializeComponent();
        }

        private void button2_Click(object sender, EventArgs e)
        {
            if (string.IsNullOrWhiteSpace(txtDestinationRow.Text))
                return;
            if (string.IsNullOrWhiteSpace(txtFromRow.Text))
                return;
            if (string.IsNullOrWhiteSpace(txtToRow.Text))
                return;
            Close();

        }
    }
}
