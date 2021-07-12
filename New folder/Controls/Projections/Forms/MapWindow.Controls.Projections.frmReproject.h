#pragma once

#include <string>
#include "exceptionhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class IMapWin; } }
namespace MapWindow { namespace Controls { namespace Projections { class ProjectionTreeView; } } }
namespace MapWindow { namespace Controls { namespace General { class LayersControl; } } }

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			class frmReproject : public Form
			{
				// Reference to MapWindow
			private:
				MapWindow::Interfaces::IMapWin *m_mapWin = nullptr;

				/// <summary>
				/// Creates a new instance of the frmAssignProjection class
				/// </summary>
			public:
				virtual ~frmReproject()
				{
					this->Dispose(true);

					delete m_mapWin;
					delete components;
					delete btnOk;
					delete btnClose;
					delete SplitContainer1;
					delete ProjectionTreeView1;
					delete LayersControl1;
					delete lblProjection;
				}

				frmReproject(MapWindow::Interfaces::IMapWin *mapWin);

				/// <summary>
				/// Checks user input to start transformation
				/// </summary>
			private:
				void btnOk_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Does the reprojection work
				/// </summary>
				void DoReprojection(IEnumerable<std::wstring> *filenames, MapWinGIS::GeoProjection *projection, bool inPlace);

				/// <summary>
				/// Updating label
				/// </summary>
				void ProjectionTreeView1_AfterSelect(std::any sender, TreeViewEventArgs *e);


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
			private:
				System::Windows::Forms::Label *lblProjection;
			};
		}
	}
}
