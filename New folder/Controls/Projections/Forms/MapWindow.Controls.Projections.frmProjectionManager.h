#pragma once

#include <string>
#include "exceptionhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class IMapWin; } }
namespace MapWindow { namespace Controls { namespace Projections { class Territory; } } }
namespace MapWindow { namespace Controls { namespace Projections { class ProjectionTreeView; } } }
namespace MapWindow { namespace Controls { namespace Projections { class ProjectionMap; } } }

// ----------------------------------------------------------------------------
// MapWindow.Controls.Projections:
// Author: Sergei Leschinski
// ----------------------------------------------------------------------------

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			/// <summary>
			/// Provides GUI to work with favorite and custom projections
			/// </summary>
			class frmProjectionManager : public Form
			{
				// Reference to MapWindow
			private:
				MapWindow::Interfaces::IMapWin *m_mapWin = nullptr;

				// the previous projection code shown
				int m_lastCode = 4326;

				/// <summary>
				/// Creates a new instance of frmProjectionManager class
				/// </summary>
			public:
				virtual ~frmProjectionManager()
				{
					this->Dispose(true);

					delete m_mapWin;
					delete components;
					delete projectionTreeView1;
					delete statusStrip1;
					delete lblGcsCount;
					delete lblPcsCount;
					delete lblX;
					delete lblY;
					delete splitContainer1;
					delete linkLabel1;
					delete txtCode;
					delete panel1;
					delete txtName;
					delete projectionMap1;
					delete txtRemarks;
					delete txtScope;
					delete btnZoomToMaxExtents;
					delete label2;
					delete label1;
					delete btnProperties;
					delete splitContainer2;
					delete btnZoomToProjection;
					delete imageList1;
				}

				frmProjectionManager(MapWindow::Interfaces::IMapWin *mapWin);

				/// <summary>
				/// Updates coordianates in the status bar
				/// </summary>
			private:
				void projectionMap1_CoordinatesChanged(double x, double y, const std::wstring &textX, const std::wstring &textY);

				/// <summary>
				/// Updting map and text
				/// </summary>
				void projectionTreeView1_CoordinateSystemSelected(Territory *cs);

				/// <summary>
				/// Show projection at spatialreference.org site
				/// </summary>
				void linkLabel1_LinkClicked(std::any sender, LinkLabelLinkClickedEventArgs *e);

				/// <summary>
				/// Zoomes to max extents
				/// </summary>
				void btnZoomToMaxExtents_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Shows properties for selected coorinate system
				/// </summary>
				void btnProperties_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Zoomes to coordinate system
				/// </summary>
				void btnZoomToProjection_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Seeking coordinate system by code enetered by user
				/// </summary>
				void txtCode_Validating(std::any sender, CancelEventArgs *e);

				/// <summary>
				/// Seeking coordinate system by code enetered by user
				/// </summary>
				void txtCode_KeyPress(std::any sender, KeyPressEventArgs *e);

				/// <summary>
				/// Seeking coordinate system by code enetered by user
				/// </summary>
				void ShowProjectionByCode();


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

				ProjectionTreeView *projectionTreeView1;
				System::Windows::Forms::StatusStrip *statusStrip1;
				System::Windows::Forms::ToolStripStatusLabel *lblGcsCount;
				System::Windows::Forms::ToolStripStatusLabel *lblPcsCount;
				System::Windows::Forms::ToolStripStatusLabel *lblX;
				System::Windows::Forms::ToolStripStatusLabel *lblY;
				System::Windows::Forms::SplitContainer *splitContainer1;
				System::Windows::Forms::LinkLabel *linkLabel1;
				System::Windows::Forms::TextBox *txtCode;
				System::Windows::Forms::Panel *panel1;
				System::Windows::Forms::TextBox *txtName;
				ProjectionMap *projectionMap1;
				System::Windows::Forms::TextBox *txtRemarks;
				System::Windows::Forms::TextBox *txtScope;
				System::Windows::Forms::Button *btnZoomToMaxExtents;
				System::Windows::Forms::Label *label2;
				System::Windows::Forms::Label *label1;
				System::Windows::Forms::Button *btnProperties;
				System::Windows::Forms::SplitContainer *splitContainer2;
				System::Windows::Forms::Button *btnZoomToProjection;
				System::Windows::Forms::ImageList *imageList1;
			};
		}
	}
}
