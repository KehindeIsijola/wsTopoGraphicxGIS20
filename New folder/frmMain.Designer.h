#include <vector>

namespace EPSG_Reference
{
	using namespace MapWindow::Controls::Projections;

	class frmMain
	{
		/// <summary>
		/// Required designer variable.
		/// </summary>
	private:
		System::ComponentModel::IContainer *components = nullptr;

		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		void Dispose(bool disposing);

//		#region Windows Form Designer generated code

		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent();

//		#endregion

		System::Windows::Forms::Button *btnUpdateAreas;
		System::Windows::Forms::SplitContainer *splitContainer1;
		System::Windows::Forms::Panel *panel1;
		System::Windows::Forms::Button *btnSetExtents;
		System::Windows::Forms::SplitContainer *splitContainer2;
		System::Windows::Forms::ToolStrip *toolStrip1;
		System::Windows::Forms::ToolStripSeparator *toolStripSeparator1;
		System::Windows::Forms::ToolStripButton *btnZoomIn;
		System::Windows::Forms::ToolStripButton *btnZoomOut;
		System::Windows::Forms::ToolStripButton *btnPan;
		System::Windows::Forms::ToolStripButton *btnSelect;
		System::Windows::Forms::ToolStripButton *btnClearExtents;
		System::Windows::Forms::StatusStrip *statusStrip1;
		System::Windows::Forms::ToolStripStatusLabel *lblPosition;
		System::Windows::Forms::ToolStripStatusLabel *lblGCS;
		System::Windows::Forms::ToolStripStatusLabel *lblPCS;
		System::Windows::Forms::ToolStripStatusLabel *lblViewBounds;
		System::Windows::Forms::ToolStripStatusLabel *lblSelection;
		System::Windows::Forms::Panel *panel2;
		System::Windows::Forms::ToolStripButton *btnFillCountryByArea;
		System::Windows::Forms::ToolStripSeparator *toolStripSeparator2;
		ProjectionTextBox *textBox1;
		ProjectionTreeView *projectionTreeView1;
		ProjectionMap *axMap1;
		System::Windows::Forms::Button *btnOk;
		System::Windows::Forms::Button *btnCancel;
	};
}