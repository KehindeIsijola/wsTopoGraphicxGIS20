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
    
    public partial class Form1 : Form
    {
        public int m_selectedIndex = 8;

        public Form1()
        {
            InitializeComponent();
        }

        private void comboBox1_Click(object sender, EventArgs e)
        {
            ComboBox cb = (ComboBox)sender;
            m_selectedIndex = cb.SelectedIndex;

        }

        private void comboBox1_MouseClick(object sender, MouseEventArgs e)
        {
            ComboBox cb = (ComboBox)sender;
            m_selectedIndex = cb.SelectedIndex;
        }

        private void button1_Click(object sender, EventArgs e)
        {
            
            m_selectedIndex = comboBox1.SelectedIndex;
            Close();

        }
    }
}
