#pragma once

#include <string>
#include <vector>
#include "stringhelper.h"
#include "tangible_filesystem.h"

// EPSG Reference: a tool for visualization of EPSG coordinate system database
// Author: Sergei Leschinski

// additional operations not intended for end users will be avialable
//#define UTILITIES

namespace EPSG_Reference
{
	class frmMain : public Form
	{
//		#region Local variables



	private:
		static const std::wstring BTN_ZOOM_IN;
		static const std::wstring BTN_ZOOM_OUT;
		static const std::wstring BTN_ZOOM_PAN;
		static const std::wstring BTN_SELECT;
		static const std::wstring BTN_CLEAR;
//		#endregion


//		#region public variables
	public:
		int epsgCode = 0;
//		#endregion

//		#region Initialization
		/// <summary>
		/// Creates as new instance of frmMain class
		/// </summary>
		virtual ~frmMain()
		{
			this->Dispose(true);

			delete components;
			delete btnUpdateAreas;
			delete splitContainer1;
			delete panel1;
			delete btnSetExtents;
			delete splitContainer2;
			delete toolStrip1;
			delete toolStripSeparator1;
			delete btnZoomIn;
			delete btnZoomOut;
			delete btnPan;
			delete btnSelect;
			delete btnClearExtents;
			delete statusStrip1;
			delete lblPosition;
			delete lblGCS;
			delete lblPCS;
			delete lblViewBounds;
			delete lblSelection;
			delete panel2;
			delete btnFillCountryByArea;
			delete toolStripSeparator2;
			delete textBox1;
			delete projectionTreeView1;
			delete axMap1;
			delete btnOk;
			delete btnCancel;
		}

		frmMain();

		/// <summary>
		/// Checks the necessary files and initializes app
		/// </summary>
	private:
		bool Initialize();
//		#endregion

//		#region Toolbar
		/// <summary>
		/// Handling item clicked event of toolstrip
		/// </summary>
		void toolStrip1_ItemClicked(std::any sender, ToolStripItemClickedEventArgs *e);
//		#endregion

		/// <summary>
		/// Updates status bar with information about the number of selected CS
		/// </summary>
		void UpdateStatusBar(int gcsCount, int pcsCount);

//		#region Map Events
		/// <summary>
		/// Chooses extents to show in tree view
		/// </summary>
		void axMap1_SelectBoxFinal(std::any sender, AxMapWinGIS::_DMapEvents_SelectBoxFinalEvent *e);

		/// <summary>
		/// Shows cursor position in projected coordinates
		/// </summary>
		void axMap1_MouseMoveEvent(std::any sender, AxMapWinGIS::_DMapEvents_MouseMoveEvent *e);
//		#endregion

//		#region TreeView Events
		/// <summary>
		/// Showing selection coordinate system
		/// </summary>
		/// <param name="cs"></param>
		void projectionTreeView1_CoordinateSystemSelected(Territory *cs);


//		#endregion

//		#region Utilities
		/// <summary>
		/// Fills country by field table in EPSG database
		/// </summary>
		/// <param name="sender"></param>
		/// <param name="e"></param>
		void btnFillCountryByArea_Click(std::any sender, EventArgs *e);
//		#endregion

		void btnOk_Click(std::any sender, EventArgs *e);

		void btnCancel_Click(std::any sender, EventArgs *e);



		/// <summary>
		/// Required designer variable.
		/// </summary>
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
