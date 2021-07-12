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
    public partial class Form1 : Form
    {
        /// <summary>
        /// 
        /// </summary>
        public int m_selectedIndex = 8;
        /// <summary>
        /// 
        /// </summary>
        public Form1()
        {
            InitializeComponent();
            comboBox1.SelectedIndex = m_selectedIndex;
        }

        private void comboBox1_Click(object sender, EventArgs e)
        {
            m_selectedIndex = comboBox1.SelectedIndex;

        }

        private void comboBox1_MouseClick(object sender, MouseEventArgs e)
        {
            m_selectedIndex = comboBox1.SelectedIndex;
        }

        private void button1_Click(object sender, EventArgs e)
        {
            if (comboBox1.SelectedIndex > 4)
            {
                m_selectedIndex = comboBox1.SelectedIndex;
                Close();
            }

        }

        private void comboBox1_SelectedIndexChanged(object sender, EventArgs e)
        {
            ComboBox cb = (ComboBox)sender;
            m_selectedIndex = cb.SelectedIndex;
 //           MessageBox.Show(m_selectedIndex.ToString());
        }

        private void Form1_KeyDown(object sender, KeyEventArgs e)
        {
            if(e.KeyCode == Keys.Enter)
            {
                m_selectedIndex = comboBox1.SelectedIndex;
                Close();

            }
        }
    }
}
