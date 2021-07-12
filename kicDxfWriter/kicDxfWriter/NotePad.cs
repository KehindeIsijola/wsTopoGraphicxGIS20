using System;
using System.Collections;
using System.Windows.Forms;

namespace kicDxfWriter
{
    public partial class NotePad : Form
    {
        public ArrayList m_strNotes = null;

        public NotePad()
        {
            InitializeComponent();
        }

        private void BtnOk_Click(object sender, EventArgs e)
        {
            m_strNotes = new ArrayList(txtNotesOnPlan.Text.Split());
        }

        private void NotePad_KeyDown(object sender, KeyEventArgs e)
        {
            if (string.IsNullOrWhiteSpace(txtNotesOnPlan.Text))
                return;

            if (e.KeyCode == Keys.Enter)
            {
                m_strNotes = new ArrayList(txtNotesOnPlan.Text.Split());
                Close();

            }

        }
    }
}
