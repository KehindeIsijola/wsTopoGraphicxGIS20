#pragma once

#include <string>
#include <vector>
#include "exceptionhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace Projections { class ProjectionDatabase; } } }
namespace MapWindow { namespace Controls { namespace Projections { class CoordinateSystem; } } }
namespace MapWindow { namespace Controls { namespace Projections { class ProjectionTextBox; } } }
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
			/// Displays dialog with projection properties. Allows modification of the projection dialogs.
			/// </summary>
			class frmProjectionProperties : public Form
			{
		//		#region Declarations
				/// <summary>
				/// Underlying geoprojection object
				/// </summary>
			private:
				GeoProjection *m_proj = nullptr;

				/// <summary>
				/// Reference to treeview for searching by EPSG code, currently not needed
				/// </summary>
				ProjectionDatabase *m_database = nullptr;

				// At least one dialect was either added or removed
				bool m_dialectsChanged = false;

				// well-known coordinate system (in case one was passed)
				CoordinateSystem *m_coordinateSystem = nullptr;

				// max index in the list
				int m_index = 0;
		//		#endregion

		//		#region Constructors
				/// <summary>
				/// Creates a new instance of ProjectionViewer class
				/// </summary>
			public:
				virtual ~frmProjectionProperties()
				{
					this->Dispose(true);

					delete m_proj;
					delete m_database;
					delete m_coordinateSystem;
					delete components;
					delete label1;
					delete txtName;
					delete label3;
					delete txtCode;
					delete linkLabel1;
					delete tabPage1;
					delete tabPage2;
					delete tabPage4;
					delete txtScope;
					delete txtRemarks;
					delete label4;
					delete label2;
					delete label5;
					delete txtAreaName;
					delete label8;
					delete txtProj4;
					delete projectionTextBox1;
					delete projectionMap1;
					delete btnOk;
					delete btnCopy;
					delete groupBox1;
					delete btnCancel;
					delete tabControl1;
					delete tabPage3;
					delete btnAdd;
					delete txtDialect;
					delete label6;
					delete btnRemove;
					delete label7;
					delete btnEdit;
					delete listView1;
					delete columnHeader2;
					delete columnHeader1;
					delete columnHeader3;
				}

				frmProjectionProperties(CoordinateSystem *projection, ProjectionDatabase *database);

				/// <summary>
				/// Creates a new instance of ProjectionViewer class
				/// </summary>
				frmProjectionProperties(MapWinGIS::GeoProjection *projection);
		//		#endregion

		//		#region Show projection
				/// <summary>
				/// Shows string for the selected projection
				/// </summary>
			private:
				void listView1_SelectedIndexChanged(std::any sender, EventArgs *e);

				/// <summary>
				/// Shows information about selected projection
				/// </summary>
				/// <param name="projection"></param>
			public:
				void ShowProjection(CoordinateSystem *projection);

				/// <summary>
				/// Shows information about unrecognized projection
				/// </summary>
				void ShowProjection(MapWinGIS::GeoProjection *projection);
		//		#endregion

		//		#region Interaction
				/// <summary>
				/// Shows map control on the second tab only
				/// </summary>
			private:
				void tabControl1_SelectedIndexChanged(std::any sender, EventArgs *e);

				/// <summary>
				/// Updates size of tab pages. They tend to forget updting without it.
				/// </summary>
				void tabControl1_SizeChanged(std::any sender, EventArgs *e);

				void ProjectionViewer_SizeChanged(std::any sender, EventArgs *e);

				/// <summary>
				/// Copies WRT string to clipboard
				/// </summary>
				void btnCopy_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Shows spatialreference.org page for the projection
				/// </summary>
				void linkLabel1_LinkClicked(std::any sender, System::Windows::Forms::LinkLabelLinkClickedEventArgs *e);
		//		#endregion

		//		#region Dialects
				/// <summary>
				/// Adds a dialect formulation to the list
				/// </summary>
				void btnAdd_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Removes a dialect string from the list
				/// </summary>
				void btnRemove_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Saving dialects if needed
				/// </summary>
				void btnOk_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Displays a single projection string
				/// </summary>
				/// <param name="item">Listview item</param>
				/// <param name="projection">String to display</param>
				void UpdateDialectString(ListViewItem *item, const std::wstring &projection);

				/// <summary>
				/// Edits projection string. Returns true if editing took place
				/// </summary>
				void EditProjection();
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

		//		#region Component Designer generated code

				/// <summary> 
				/// Required method for Designer support - do not modify 
				/// the contents of this method with the code editor.
				/// </summary>
				void InitializeComponent();

		//		#endregion

				System::Windows::Forms::Label *label1;
				System::Windows::Forms::TextBox *txtName;
				System::Windows::Forms::Label *label3;
				System::Windows::Forms::TextBox *txtCode;
				System::Windows::Forms::LinkLabel *linkLabel1;
				System::Windows::Forms::TabPage *tabPage1;
				System::Windows::Forms::TabPage *tabPage2;
				System::Windows::Forms::TabPage *tabPage4;
				System::Windows::Forms::TextBox *txtScope;
				System::Windows::Forms::TextBox *txtRemarks;
				System::Windows::Forms::Label *label4;
				System::Windows::Forms::Label *label2;
				System::Windows::Forms::Label *label5;
				System::Windows::Forms::TextBox *txtAreaName;
				System::Windows::Forms::Label *label8;
				System::Windows::Forms::TextBox *txtProj4;
				ProjectionTextBox *projectionTextBox1;
				ProjectionMap *projectionMap1;
				System::Windows::Forms::Button *btnOk;
				System::Windows::Forms::Button *btnCopy;
				System::Windows::Forms::GroupBox *groupBox1;
				System::Windows::Forms::Button *btnCancel;
			public:
				System::Windows::Forms::TabControl *tabControl1;
			private:
				System::Windows::Forms::TabPage *tabPage3;
				System::Windows::Forms::Button *btnAdd;
				System::Windows::Forms::TextBox *txtDialect;
				System::Windows::Forms::Label *label6;
				System::Windows::Forms::Button *btnRemove;
				System::Windows::Forms::Label *label7;
				System::Windows::Forms::Button *btnEdit;
				System::Windows::Forms::ListView *listView1;
				System::Windows::Forms::ColumnHeader *columnHeader2;
				System::Windows::Forms::ColumnHeader *columnHeader1;
				System::Windows::Forms::ColumnHeader *columnHeader3;
			};
		}
	}
}
