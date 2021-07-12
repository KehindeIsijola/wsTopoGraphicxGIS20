using System;
using System.IO;
using System.Windows.Forms;

namespace kicDxfWriter
{
    public partial class MergecsvFiles : Form
    {
        public MergecsvFiles()
        {
            InitializeComponent();
        }

        private void BtnFile1_Click(object sender, EventArgs e)
        {
            OpenFileDialog sfd = new OpenFileDialog
            {
                Filter = "CSV (*.csv)|*.csv",
                FileName = "DxfCreator1.csv",
                CheckPathExists = true,
                CheckFileExists = true
            };

            if (sfd.ShowDialog() == DialogResult.OK)
            {
                if (!File.Exists(sfd.FileName))
                {

                    MessageBox.Show("File must exist and must have been saved through dxf writer", "File Not Found", MessageBoxButtons.OK);
                    return;
               }
                
                _textBoxFile1.Text = sfd.FileName;
                _textBoxFile1.Update();
            }

        }

        private void BtnFile2_Click(object sender, EventArgs e)
        {
            OpenFileDialog sfd = new OpenFileDialog
            {
                Filter = "CSV (*.csv)|*.csv",
                FileName = "DxfCreator1.csv",
                CheckPathExists = true,
                CheckFileExists = true
            };

            if (sfd.ShowDialog() == DialogResult.OK)
            {
                if (!File.Exists(sfd.FileName))
                {
                    MessageBox.Show("File must exist and must have been saved through dxf writer", "File Not Found", MessageBoxButtons.OK);
                    return;
                }
                 _textBoxFile2.Text = sfd.FileName;
                 _textBoxFile2.Update();
            }

        }

        private void BtnMergedFile_Click(object sender, EventArgs e)
        {
            OpenFileDialog sfd1 = new OpenFileDialog
            {
                Filter = "CSV (*.csv)|*.csv",
                FileName = "DxfCreator1.csv",
                CheckPathExists = false,
                CheckFileExists = false
            };

            if (sfd1.ShowDialog() == DialogResult.OK)
            {
                if (File.Exists(sfd1.FileName))
                {
                    MessageBox.Show("File must not exist", "File error", MessageBoxButtons.OK);
                    return;
                }
                 _textBoxMergedFile.Text = sfd1.FileName;

                _textBoxMergedFile.Update();
            }

        }

        private void BtnOk_Click(object sender, EventArgs e)
        {
            this.Close();
        }

        private void BtnCancel_Click(object sender, EventArgs e)
        {

        }

        private void MergecsvFiles_Load(object sender, EventArgs e)
        {

        }
    }
}
