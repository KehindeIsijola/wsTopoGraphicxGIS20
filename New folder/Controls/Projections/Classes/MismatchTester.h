#pragma once

#include <string>
#include <stdexcept>
#include "exceptionhelper.h"
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class IMapWin; } }
namespace MapWindow { namespace Controls { namespace Projections { class frmTesterReport; } } }
namespace MapWindow { namespace Controls { class LayerSource; } }

// MapWindow.Controls.Projections.MismatcTester
// Author: Sergei Leschinski
// Created: 20 July 2011

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			using namespace MapWindow::Interfaces;

			/// <summary>
			/// Possible results of testing
			/// </summary>
			enum class TestingResult
			{
				/// <summary>
				/// Object is ok or user has ignored the mismatch
				/// </summary>
				Ok = 0,
				/// <summary>
				/// File should be skipped
				/// </summary>
				SkipFile = 1,
				/// <summary>
				/// Operatio should be canceled
				/// </summary>
				CancelOperation = 2,
				/// <summary>
				/// Error occured while processing
				/// </summary>
				Error = 3,
				/// <summary>
				/// The layer object was substituted by another file
				/// </summary>
				Substituted = 4
			};

			/// <summary>
			/// A class to handle various projection mismatch scenarious while adding a layer to the map
			/// </summary>
			class MismatchTester
			{
		//		#region Declaration

				// Reference to MapWindow
			private:
				MapWindow::Interfaces::IMapWin *m_mapWin = nullptr;

				// a from to show report in
				frmTesterReport *m_report = new frmTesterReport();

				// prevents showing the dialog for the group of files when the user don't want to        
				bool m_usePreviousAnswerMismatch = false;

				// prevents showing the dialog for the group of files when the user don't want to        
				bool m_usePreviousAnswerAbsence = false;

		//		#endregion

		//		#region Constructor
				/// <summary>
				/// Creates a new instance of MismatchTester class
				/// </summary>
			public:
				virtual ~MismatchTester()
				{
					delete m_mapWin;
					delete m_report;
				}

				MismatchTester(MapWindow::Interfaces::IMapWin *mapWin);
		//		#endregion

		//		#region Properties
				/// <summary>
				/// Gets the list of files where projection mismatch happened (or projction absence)
				/// </summary>
				int getFileCount() const;
		//		#endregion

		//		#region Report methods
				void ShowReprojectionProgress(MapWinGIS::GeoProjection *proj);

				void ShowReport(MapWinGIS::GeoProjection *proj);

				void HideProgress();
		//		#endregion

		//		#region Testing

				/// <summary>
				/// Tests projection of a single layer, type of layer is determined by extention
				/// </summary>
				TestingResult TestLayer(const std::wstring &filename, std::wstring &newName);

				/// <summary>
				/// Tests projection of a single layer
				/// </summary>
				/// <param name="layer">Shapefile or grid object</param>
				/// <param name="mapWin">Reference to MapWindow</param>
				TestingResult TestLayer(LayerSource *layer, LayerSource *&newLayer);


		//		#endregion
			};
		}
	}
}
