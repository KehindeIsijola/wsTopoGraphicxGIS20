#pragma once

#include <string>
#include "exceptionhelper.h"
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class IMapWin; } }
namespace MapWindow { namespace Controls { namespace Projections { class Territory; } } }
namespace MapWindow { namespace Controls { namespace Projections { class ProjectionTreeView; } } }
namespace MapWindow { namespace Controls { namespace General { class LayersControl; } } }

// frmAssignProjection
// Author: Sergei Leschinski

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			/// <summary>
			/// A form providing GUI for assigning projection
			/// </summary>
			class frmAssignProjection : public Form
			{
				// Reference to MapWindow
			private:
				MapWindow::Interfaces::IMapWin *m_mapWin = nullptr;

				/// <summary>
				/// Creates a new instance of the frmAssignProjection class
				/// </summary>
			public:
				virtual ~frmAssignProjection()
				{
					this->Dispose(true);

					delete m_mapWin;
					delete components;
					delete btnOk;
					delete btnClose;
					delete SplitContainer1;
					delete ProjectionTreeView1;
					delete LayersControl1;
					delete btnTest;
					delete lblProjection;
					delete toolTip1;
				}

				frmAssignProjection(MapWindow::Interfaces::IMapWin *mapWin);

				/// <summary>
				/// Updates the state of test button
				/// </summary>
			private:
				void RefreshControlState();

		//		#region Assign projection
				/// <summary>
				/// Runs the operation
				/// </summary>
				void btnOk_Click(std::any sender, EventArgs *e);
		//		#endregion

		//		#region Testing
				/// <summary>
				/// Tries to assign the projection and reproject the data back to WGS 84 to make sure
				/// that it is placed right on the workld map
				/// </summary>
				void btnTest_Click(std::any sender, EventArgs *e);
		//		#endregion

				/// <summary>
				/// Shows the selected projection as a label
				/// </summary>
				void ProjectionTreeView1_CoordinateSystemSelected(Territory *cs);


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

			public:
				System::Windows::Forms::Button *btnOk;
				System::Windows::Forms::Button *btnClose;
				System::Windows::Forms::SplitContainer *SplitContainer1;
				ProjectionTreeView *ProjectionTreeView1;
				MapWindow::Controls::General::LayersControl *LayersControl1;
				System::Windows::Forms::Button *btnTest;
			private:
				System::Windows::Forms::Label *lblProjection;
				System::Windows::Forms::ToolTip *toolTip1;
			};
		}
	}
}
