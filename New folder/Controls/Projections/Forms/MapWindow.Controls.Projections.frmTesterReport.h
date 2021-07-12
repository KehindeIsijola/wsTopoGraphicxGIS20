#pragma once

#include "frmTesterReport.h"
#include <string>
#include <vector>
#include "tangible_filesystem.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			/// <summary>
			/// Types of projection report
			/// </summary>

			class frmTesterReport : public Form, public MapWinGIS::ICallback
			{
		//		#region Declaration
				// Data grid view columns
			private:
				static constexpr int CMN_FILENAME = 0;
				static constexpr int CMN_PROJECTION = 1;
				static constexpr int CMN_OPERATION = 2;
				static constexpr int CMN_NEW_NAME = 3;
				static constexpr int CMN_ERROR = 4;
		//		#endregion

				/// <summary>
				/// Creates a new instance of the frmTesterReport class
				/// </summary>
			public:
				virtual ~frmTesterReport()
				{
					this->Dispose(true);

					delete components;
					delete lblProjection;
					delete progressBar1;
					delete lblFile;
					delete button1;
					delete listView1;
					delete columnHeader1;
					delete columnHeader2;
					delete columnHeader3;
					delete columnHeader4;
					delete label1;
					delete columnHeader5;
				}

				frmTesterReport();

				/// <summary>
				/// Gets the number of mismatched files
				/// </summary>
				int getMismatchedCount() const;

				/// <summary>
				/// Shows the report window as non-modal form
				/// </summary>
				/// <param name="proj">Project projection</param>
				void InitProgress(MapWinGIS::GeoProjection *proj);

				/// <summary>
				/// Shows the report as modal dialog
				/// </summary>
				/// <param name="proj">Project projection</param>
				void ShowReport(MapWinGIS::GeoProjection *proj, const std::wstring &message, ReportType type);

				/// <summary>
				/// Performs common actions for report showing which don't depend on the report type (layer loading or assignment of projection)
				/// </summary>
				/// <param name="proj"></param>
				/// <param name="message"></param>
			private:
				void ShowReportCore(MapWinGIS::GeoProjection *proj, const std::wstring &message);

				/// <summary>
				/// Displays project projection
				/// </summary>
				/// <param name="proj"></param>
				void SetProjectProjection(MapWinGIS::GeoProjection *proj, ReportType reportType);

				/// <summary>
				/// Adds new file to the report
				/// </summary>
				/// <param name="name">Filename</param>
				/// <param name="projection">Projection name</param>
				/// <param name="operation">Operation that was applied to the file</param>
				/// <param name="newName">The new name of the file (in case of reprojection)</param>
			public:
				void AddFile(const std::wstring &filename, const std::wstring &projection, ProjectionOperaion operation, const std::wstring &newName);

		//		#region ICallback Members

				void ShowFilename(const std::wstring &filename);

				void ClearFilename();

				void Progress(const std::wstring &KeyOfSender, int Percent, const std::wstring &Message);

				void Error(const std::wstring &KeyOfSender, const std::wstring &ErrorMsg);
		//		#endregion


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

				System::Windows::Forms::Label *lblProjection;
				System::Windows::Forms::ProgressBar *progressBar1;
				System::Windows::Forms::Label *lblFile;
				System::Windows::Forms::Button *button1;
				System::Windows::Forms::ListView *listView1;
				System::Windows::Forms::ColumnHeader *columnHeader1;
				System::Windows::Forms::ColumnHeader *columnHeader2;
				System::Windows::Forms::ColumnHeader *columnHeader3;
				System::Windows::Forms::ColumnHeader *columnHeader4;
			public:
				System::Windows::Forms::Label *label1;
			private:
				System::Windows::Forms::ColumnHeader *columnHeader5;

			};
		}
	}
}
