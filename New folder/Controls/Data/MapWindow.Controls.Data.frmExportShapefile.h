#pragma once

#include <string>
#include <vector>
#include "exceptionhelper.h"
#include "floating_point_to_integer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class IMapWin; } }

// frmExportShapefile
// Author: Sergei Leschinski
// Created: 09 sep 2011

namespace MapWindow
{
	namespace Controls
	{
		namespace Data
		{
			/// <summary>
			/// Provides GUI to export shapefiles to the database
			/// </summary>
			class frmExportShapefile : public Form
			{
		//		#region Declrations

				// Reference to MapWindow
			private:
				MapWindow::Interfaces::IMapWin *m_mapWin = nullptr;

		//		#endregion

		//		#region Constructor
				/// <summary>
				/// Creates a new instance of the frmExportShapefile class
				/// </summary>
			public:
				virtual ~frmExportShapefile()
				{
					this->Dispose(true);

					delete m_mapWin;
					delete components;
					delete listView1;
					delete columnHeader1;
					delete GroupBox3;
					delete btnTest;
					delete btnBrowse;
					delete txtFilename;
					delete groupBox1;
					delete btnOk;
					delete btnCancel;
					delete chkOverwrite;
					delete chkSelectAll;
				}

				frmExportShapefile(MapWindow::Interfaces::IMapWin *mapWin);
		//		#endregion

		//		#region Selection
				/// <summary>
				/// Chooses the database
				/// </summary>
			private:
				void btnBrowse_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Tests connection to the selected database
				/// </summary>
				void btnTest_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Toogles the selected state for each shapefile
				/// </summary>
				void chkSelectAll_CheckedChanged(std::any sender, EventArgs *e);
		//		#endregion

		//		#region Exporting
				/// <summary>
				/// Exports the selected layers
				/// </summary>
				void btnOk_Click(std::any sender, EventArgs *e);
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

				System::Windows::Forms::ListView *listView1;
				System::Windows::Forms::ColumnHeader *columnHeader1;
			public:
				System::Windows::Forms::GroupBox *GroupBox3;
			private:
				System::Windows::Forms::Button *btnTest;
			public:
				System::Windows::Forms::Button *btnBrowse;
				System::Windows::Forms::TextBox *txtFilename;
			private:
				System::Windows::Forms::GroupBox *groupBox1;
				System::Windows::Forms::Button *btnOk;
				System::Windows::Forms::Button *btnCancel;
				System::Windows::Forms::CheckBox *chkOverwrite;
				System::Windows::Forms::CheckBox *chkSelectAll;
			};
		}
	}
}
