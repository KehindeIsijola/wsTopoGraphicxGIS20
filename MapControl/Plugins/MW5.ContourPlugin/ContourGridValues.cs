using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using MW5.ContourPlugin.Menu;

namespace MW5.ContourPlugin
{
    public partial class ContourGridValues : Form
    {

        private MenuListener pParent = null;
 //       int i = 0;
        public int it = 0;
        public ContourGridValues()
        {
            InitializeComponent();
        }

        public ContourGridValues(Object parent)
        {
            InitializeComponent();
            pParent = (MenuListener)parent;
        }

        private void textBox1_TextChanged(object sender, EventArgs e)
        {
            pParent._lowerLeft_X = Convert.ToDouble(textBox1.Text);
            pParent.Griding();
        }

        private void textBox2_TextChanged(object sender, EventArgs e)
        {
            pParent._lowerLeft_Y = Convert.ToDouble(textBox2.Text);
            pParent.Griding();

        }

        private void button1_Click(object sender, EventArgs e)
        {
            this.Hide();
        }

        private void textBox3_TextChanged(object sender, EventArgs e)
        {
            pParent.GridInterval = Convert.ToInt16(textBox2.Text);
            pParent.Griding();
        }

        private void textBox4_TextChanged(object sender, EventArgs e)
        {
            pParent.contourCount = Convert.ToInt16(textBox4.Text);
            pParent.CCChanged();
        }

        private void listBox1_SelectedIndexChanged(object sender, EventArgs e)
        {
            pParent.ChangeProjection();
        }

        private void button2_Click(object sender, EventArgs e)
        {
            /*
            if (backgroundWorker1.IsBusy != true)
            {
                backgroundWorker1.RunWorkerAsync();
            }
            */
            pParent.CreateContour();
        }

        private void ContourGridValues_Load(object sender, EventArgs e)
        {

        }

        private void textBoxRows_TextChanged(object sender, EventArgs e)
        {
            pParent.nRows = Convert.ToInt32(textBoxRows.Text);
        }

        private void textBoxCols_TextChanged(object sender, EventArgs e)
        {
            pParent.nCols = Convert.ToInt32(textBoxCols.Text);

        }

        private void dataGridView1_RowsAdded(object sender, DataGridViewRowsAddedEventArgs e)
        {
            pParent.nRows++; 
            
        }
        private void dataGridView1_RowValidating(object sender, DataGridViewCellCancelEventArgs e)
        {
               if (pParent.CheckEmptyCell(e.RowIndex))
                  e.Cancel = true;
        }

        private void dataGridView1_RowsRemoved(object sender, DataGridViewRowsRemovedEventArgs e)
        {
            pParent.nRows--;
        }

        private void button3_Click(object sender, EventArgs e)
        {
            pParent.SaveDataToFile();
        }

        private void button3_Click_1(object sender, EventArgs e)
        {
            pParent.Create3DContour();
        }


    }
}
