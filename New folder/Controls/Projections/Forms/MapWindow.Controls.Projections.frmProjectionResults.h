#pragma once

#include <string>
#include <vector>
#include "exceptionhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class IMapWin; } }
namespace MapWindow { namespace Controls { namespace Projections { class ProjectionMap; } } }
namespace MapWindow { namespace Controls { namespace General { class DataGridViewMW; } } }

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			/// <summary>
			/// Displays results of assigning projection
			/// </summary>
			class frmProjectionResults : public Form
			{
		//		#region Declarations
				// data grid view columns
			private:
				static constexpr int CMN_FILENAME = 0;
				static constexpr int CMN_COMMENTS = 1;

				// a handle of the reprojected layer on the map
				int m_layerHandle = -1;

				// refernce to MapWindow
				MapWindow::Interfaces::IMapWin *m_mapWin = nullptr;

				// shapefile that was reprojected
				MapWinGIS::Shapefile *m_shapefile = nullptr;
		//		#endregion

				/// <summary>
				/// Creates a new instance of the frmProjectionResults class
				/// </summary>
			public:
				virtual ~frmProjectionResults()
				{
					this->Dispose(true);

					delete m_mapWin;
					delete m_shapefile;
					delete components;
					delete splitContainer1;
					delete projectionMap1;
					delete dgv;
					delete Column1;
					delete Column2;
					delete btnCancel;
					delete statusStrip1;
					delete lblX;
					delete lblY;
					delete lblProjection;
				}

				frmProjectionResults(MapWindow::Interfaces::IMapWin *mapWin);

				/// <summary>
				/// Displays map coordinate when a mouse moves
				/// </summary>
			private:
				void projectionMap1_CoordinatesChanged(double x, double y, const std::wstring &textX, const std::wstring &textY);

				/// <summary>
				/// Destructor. Closes all the opened shapefiles
				/// </summary>
//C# TO C++ CONVERTER WARNING: Unlike C#, there is no automatic call to this finalizer method in native C++:
				void Finalize();

				/// <summary>
				/// Assignes selected projection and displays results
				/// </summary>
			public:
				bool Assign(const std::wstring &filename, MapWinGIS::GeoProjection *proj);

				/// <summary>
				/// Displaying selected layer on the map
				/// </summary>
			private:
				void AddShapefile(MapWinGIS::Shapefile *sf);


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

				System::Windows::Forms::SplitContainer *splitContainer1;
				ProjectionMap *projectionMap1;
				MapWindow::Controls::General::DataGridViewMW *dgv;
				System::Windows::Forms::DataGridViewTextBoxColumn *Column1;
				System::Windows::Forms::DataGridViewTextBoxColumn *Column2;
				System::Windows::Forms::Button *btnCancel;
				System::Windows::Forms::StatusStrip *statusStrip1;
				System::Windows::Forms::ToolStripStatusLabel *lblX;
				System::Windows::Forms::ToolStripStatusLabel *lblY;
				System::Windows::Forms::ToolStripStatusLabel *lblProjection;
			};
		}
	}
}
