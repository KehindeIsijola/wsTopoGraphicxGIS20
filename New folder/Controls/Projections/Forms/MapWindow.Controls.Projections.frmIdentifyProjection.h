#pragma once

#include "exceptionhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class IMapWin; } }

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
		//	#region Usings
		//	#endregion

			/// <summary>
			/// Provides GUI for identification of unknown projection (finding exiting EPSG code for it)
			/// </summary>
			class frmIdentifyProjection : public Form
			{
				/// Refrence to MapWindow
			private:
				MapWindow::Interfaces::IMapWin *m_mapWin = nullptr;

				// Bounds to compare projection
				MapWinGIS::Extents *m_bounds = nullptr;

				// prevents undesired events on loading        
				bool m_noEvents = false;

		//		#region Initilization
				/// <summary>
				/// Creates a new instance of the frmIdentifyProjection class
				/// </summary>
			public:
				virtual ~frmIdentifyProjection()
				{
					this->Dispose(true);

					delete m_mapWin;
					delete m_bounds;
					delete components;
					delete label1;
					delete label2;
					delete btnStart;
					delete btnCancel;
					delete textBox1;
					delete label3;
					delete cboLayer;
					delete chkBreak;
					delete listBox1;
					delete lblStandard;
				}

				frmIdentifyProjection(MapWindow::Interfaces::IMapWin *mapWin);

				/// <summary>
				/// Constructor with bounds
				/// </summary>
				frmIdentifyProjection(MapWindow::Interfaces::IMapWin *mapWin, MapWinGIS::Extents *bounds);
		//		#endregion

		//		#region Interaction
				/// <summary>
				/// Displays projection for the layer
				/// </summary>
			private:
				void cboLayer_SelectedIndexChanged(std::any sender, EventArgs *e);

				/// <summary>
				/// Shows properties for the selected CS
				/// </summary>
				void listBox1_MouseDoubleClick(std::any sender, MouseEventArgs *e);
		//		#endregion

		//		#region Identification
				/// <summary>
				/// Starts identification
				/// </summary>
				void btnStart_Click(std::any sender, EventArgs *e);
		//		#endregion

		//		#region Additional
				/// <summary>
				/// Adds proj4 string for database
				/// </summary>
				void btnUpdateDb_Click(std::any sender, EventArgs *e);
		//		#endregion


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

				System::Windows::Forms::Label *label1;
				System::Windows::Forms::Label *label2;
				System::Windows::Forms::Button *btnStart;
				System::Windows::Forms::Button *btnCancel;
			public:
				System::Windows::Forms::TextBox *textBox1;
			private:
				System::Windows::Forms::Label *label3;
				System::Windows::Forms::ComboBox *cboLayer;
				System::Windows::Forms::CheckBox *chkBreak;
				System::Windows::Forms::ListBox *listBox1;
				System::Windows::Forms::Label *lblStandard;
			};
		}
	}
}
