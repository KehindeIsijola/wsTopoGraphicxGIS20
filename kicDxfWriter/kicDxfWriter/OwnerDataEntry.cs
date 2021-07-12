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
    public partial class OwnerDataEntry : Form
    {
        public string m_txtLocation;
        public string m_txtName;
        public string m_txtRegistrationNo;
        public string m_txtPhoneNo;
        public string m_txtSurveyorAdd;
        public string m_txtSurveyorName;
        public string m_txtPlanNumber;
        public string m_txtLGA;
        public string m_txtScale;
        public string m_txtNoSegs;
        public int m_VergePlots;
        public int m_RedCopyPlotting;
        public int m_PerBlockListing;
        public string m_txtDate;
        public string m_txtOutputFolder;
        public string m_txtState;
        public string m_txtBorderGap;
        public string m_txtGridY;
        public string m_txtGridX;
        public string m_txtOrigin;
        public string m_txtRefPlanNo;
        public int m_BluePaper;

        public OwnerDataEntry()
        {
            InitializeComponent();
        }

        private void OwnerDataEntry_Load(object sender, EventArgs e)
        {

            m_txtScale = "500";
            monthCalendar1.SelectionStart = DateTime.Today;
            txtDate.Text = monthCalendar1.TodayDate.ToString("dd-MM-yyyy");
            txtDate.Update();
        }

        private void TxtScale_KeyDown(object sender, KeyEventArgs e)
        {
        }


        private void TxtRegistrationNo_PreviewKeyDown(object sender, PreviewKeyDownEventArgs e)
        {
        }

        private void TxtScale_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (!char.IsControl(e.KeyChar) && !char.IsDigit(e.KeyChar) && (e.KeyChar != '.') && (e.KeyChar != '-'))
            {
                e.Handled = true;
            }

        }

        private void TxtRegistrationNo_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (!char.IsControl(e.KeyChar) && !char.IsDigit(e.KeyChar) && (e.KeyChar != '.') && (e.KeyChar != '-'))
            {
                e.Handled = true;
            }

        }

        private void TxtPhoneNo_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (!char.IsControl(e.KeyChar) && !char.IsDigit(e.KeyChar) && (e.KeyChar != '.'))
            {
                e.Handled = true;
            }

        }

        private void TxtNoSegs_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (!char.IsControl(e.KeyChar) && !char.IsDigit(e.KeyChar) && (e.KeyChar != '.') && (e.KeyChar != '-'))
            {
                e.Handled = true;
                txtNoSegs.MaxLength = 3;
            }

        }

        private void TxtDate_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (!char.IsControl(e.KeyChar) && !char.IsDigit(e.KeyChar) && (e.KeyChar != '.'))
            {
                e.Handled = true;
            }

        }

        private void TxtDate_TextChanged(object sender, EventArgs e)
        {
            char[] chars = { ' ', '\\', '/','-' };
            string[] strDate = txtDate.Text.Split(chars);
           // DateTime dt = new DateTime(Convert.ToInt32(strDate[2]), Convert.ToInt32(strDate[1]), Convert.ToInt32(strDate[0]));
           // monthCalendar1.SetDate(dt);
           // monthCalendar1.Update();
        }

        private void MonthCalendar1_DateSelected(object sender, DateRangeEventArgs e)
        {
            txtDate.Text = e.Start.ToShortDateString();

        }

        private void CmbScale_SelectedIndexChanged(object sender, EventArgs e)
        {
            m_txtScale = cmbScale.SelectedText;
        }

        private void BtnOK_Click(object sender, EventArgs e)
        {
            m_txtLocation = txtLocation.Text; ;
            m_txtName = txtName.Text;
            m_txtRegistrationNo = txtRegistrationNo.Text;
            m_txtPhoneNo = txtPhoneNo.Text;
            m_txtSurveyorAdd = txtAddressSurveyor.Text;
            m_txtSurveyorName = txtSurveyorName.Text;
            m_txtPlanNumber = txtPlanNumber.Text;
            m_txtLGA = txtLGA.Text;
            m_txtNoSegs = txtNoSegs.Text;
            m_VergePlots = chkVergePlots.Checked ? 1 : 0;
            m_RedCopyPlotting = chkRedCopyPlotting.Checked ? 1 : 0;
            m_PerBlockListing = chkPerBlockListing.Checked ? 1 : 0;
            m_BluePaper = chkBluePaper.Checked ? 1 : 0;
            m_txtDate = txtDate.Text;
            m_txtOutputFolder = txtOutputFolder.Text;
            m_txtState = txtState.Text;
            m_txtBorderGap = txtBorderGap.Text;
            m_txtGridY = txtGridY.Text;
            m_txtGridX = txtGridX.Text;
            m_txtOrigin = txtSurveyOrigin.Text;
            m_txtRefPlanNo = txtRefPlanNo.Text;
        Close();
        }

        private void TxtSurveyorName_TextChanged(object sender, EventArgs e)
        {

        }

        private void TxtAddressSurveyor_TextChanged(object sender, EventArgs e)
        {

        }

        private void TxtOutputFolder_KeyPress(object sender, KeyPressEventArgs e)
        {
            //  if (!char.IsControl(e.KeyChar) && !char.IsDigit(e.KeyChar))
            // {
            //     e.Handled = true;
            // }
        }

        private void BtnBrouser_Click(object sender, EventArgs e)
        {
            FolderBrowserDialog folderBrowser = new FolderBrowserDialog();
            if (folderBrowser.ShowDialog() == DialogResult.OK)
            {
                txtOutputFolder.Text = folderBrowser.SelectedPath;
                txtOutputFolder.Update();

            }
        }

        private void txtState_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (!char.IsControl(e.KeyChar) && !char.IsDigit(e.KeyChar) && (e.KeyChar != '.'))
            {
                e.Handled = true;
            }

        }

        private void txtGridX_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (!char.IsControl(e.KeyChar) && !char.IsDigit(e.KeyChar) && (e.KeyChar != '-'))
            {
                e.Handled = true;
            }

        }

        private void txtGridY_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (!char.IsControl(e.KeyChar) && !char.IsDigit(e.KeyChar) && (e.KeyChar != '-'))
            {
                e.Handled = true;
            }

        }

        private void txtBorderGap_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (!char.IsControl(e.KeyChar) && !char.IsDigit(e.KeyChar) && (e.KeyChar != '-'))
            {
                e.Handled = true;
            }

        }
    }
}