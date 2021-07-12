#pragma once

#include <string>
#include <vector>
#include "exceptionhelper.h"
#include "floating_point_to_integer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class IMapWin; } }

namespace MapWindow
{
	namespace Data
	{
		class frmImportShapefile : public Form
		{
			// Reference to MapWindow
		private:
			MapWindow::Interfaces::IMapWin *m_mapWin = nullptr;

	//		#region Constructor
			/// <summary>
			/// Creates a new instance of the frmImportShapefile dialog
			/// </summary>
		public:
			virtual ~frmImportShapefile()
			{
				this->Dispose(true);

				delete m_mapWin;
				delete components;
				delete btnCancel;
				delete GroupBox3;
				delete btnTest;
				delete btnBrowse;
				delete txtFilename;
				delete groupBox1;
				delete listView1;
				delete columnHeader1;
				delete chkSelectAll;
				delete lblFormat;
				delete btnOk;
			}

			frmImportShapefile(MapWindow::Interfaces::IMapWin *mapWin);
	//		#endregion

	//		#region Selection
			/// <summary>
			/// Tests database connection
			/// </summary>
		private:
			void btnTest_Click(std::any sender, EventArgs *e);

			/// <summary>
			/// Toogles the selected state for each shapefile
			/// </summary>
			void chkSelectAll_CheckedChanged(std::any sender, EventArgs *e);

			/// <summary>
			/// Chooses the database
			/// </summary>
			void btnBrowse_Click(std::any sender, EventArgs *e);

			/// <summary>
			/// Refresh tables list in the selected database
			/// </summary>
			void RefreshTables();
	//		#endregion

	//		#region Import tables
			/// <summary>
			/// Exports the selected layers
			/// </summary>
			void btnOk_Click(std::any sender, EventArgs *e);
	//		#endregion

			/// <summary>
			/// Temporary
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
			void btnColumns_Click(std::any sender, EventArgs *e);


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

			System::Windows::Forms::Button *btnCancel;
		public:
			System::Windows::Forms::GroupBox *GroupBox3;
		private:
			System::Windows::Forms::Button *btnTest;
		public:
			System::Windows::Forms::Button *btnBrowse;
			System::Windows::Forms::TextBox *txtFilename;
		private:
			System::Windows::Forms::GroupBox *groupBox1;
			System::Windows::Forms::ListView *listView1;
			System::Windows::Forms::ColumnHeader *columnHeader1;
			System::Windows::Forms::CheckBox *chkSelectAll;
			System::Windows::Forms::Label *lblFormat;
			System::Windows::Forms::Button *btnOk;
		};
	}
}
