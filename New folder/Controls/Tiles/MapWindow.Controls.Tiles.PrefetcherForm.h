#pragma once

#include <string>
#include <vector>
#include "exceptionhelper.h"
#include "stringhelper.h"
#include "tangible_filesystem.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{
		//	#region Usings
		//	#endregion

			/// <summary>
			/// form helping to prefetch tiles on local db
			/// </summary>
			class PrefetcherForm : public Form
			{
		#if defined(OCX_VERSION49)
			public:
				MapWinGIS::Tiles *tiles = nullptr;
				Extents *extents = nullptr;
			private:
				int row = -1;

		//		#region Contsructor
				/// <summary>
				/// Creates a new instance of the tile prefetcher
				/// </summary>
			public:
				virtual ~PrefetcherForm()
				{
					this->Dispose(true);

					delete tiles;
					delete extents;
					delete components;
					delete listView1;
					delete columnHeader1;
					delete Ok;
					delete btnCancel;
					delete columnHeader5;
					delete columnHeader6;
					delete columnHeader7;
					delete label3;
					delete chkSelectAll;
					delete treeView1;
					delete columnHeader2;
					delete txtExtents;
					delete btnChoose;
					delete label1;
					delete txtDatabase;
					delete btnChangeDiskLocation;
					delete lblStatus;
					delete columnHeader3;
				}

				PrefetcherForm(Extents *ext, int provider, const std::wstring &dbFilename);

				/// <summary>
				/// Displayes extents at the textbox
				/// </summary>
				/// <param name="ext"></param>
			private:
				void SetExtents(Extents *ext);

				/// <summary>
				/// Fills tiles info by scale for a given provider
				/// </summary>
				void treeView1_AfterSelect(std::any sender, TreeViewEventArgs *e);

				/// <summary>
				/// Fill listview with available scale for the provider
				/// </summary>
				void FillListView();

				/// <summary>
				/// Updates number of tiles that already present in the database
				/// </summary>
				void UpdateTileCount();
		//		#endregion

		//		#region Start prefetching

				/// <summary>
				/// Starts the loading routine
				/// </summary>
				void Ok_Click_1(std::any sender, EventArgs *e);

			public:
				bool RowChecked();
				int GetRowZoom();

				bool MoveToNextRow();
				bool MoveFirst();
				bool HasRow();

				using SetTextDelegate = std::function<void (const std::wstring &s)>;
				void SetRowStatus(const std::wstring &s);
				void SetRowCount(int count);

		//		#endregion

			   /// <summary>
			   /// Gets a selected provider
			   /// </summary>
			   int getSelectedProvider() const;

				/// <summary>
				/// Saves the state of the tree
				/// </summary>
			private:
				void PrefetcherForm_FormClosing(std::any sender, FormClosingEventArgs *e);

				/// <summary>
				/// Toggles on/off all the checkboxes
				/// </summary>
				void chkSelectAll_CheckedChanged_1(std::any sender, EventArgs *e);

				/// <summary>
				/// Display dialog to type the extents
				/// </summary>
				/// <param name="sender"></param>
				/// <param name="e"></param>
				void btnChoose_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Sets the new location of the disk cache
				/// </summary>
				void btnChangeDiskLocation_Click(std::any sender, EventArgs *e);

				void btnCancel_Click(std::any sender, EventArgs *e);
		#endif


			  /// <summary>
			  /// Required designer variable.
			  /// </summary>
			  System::ComponentModel::IContainer *components = nullptr;

			  /// <summary>
			  /// Clean up any resources being used.
			  /// </summary>
			  /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			  void Dispose(bool disposing);

		//	  #region Windows Form Designer generated code

			  /// <summary>
			  /// Required method for Designer support - do not modify
			  /// the contents of this method with the code editor.
			  /// </summary>
			  void InitializeComponent();

		//	  #endregion

			  System::Windows::Forms::ListView *listView1;
			  System::Windows::Forms::ColumnHeader *columnHeader1;
			  System::Windows::Forms::Button *Ok;
			  System::Windows::Forms::Button *btnCancel;
			  System::Windows::Forms::ColumnHeader *columnHeader5;
			  System::Windows::Forms::ColumnHeader *columnHeader6;
			  System::Windows::Forms::ColumnHeader *columnHeader7;
			  System::Windows::Forms::Label *label3;
			  System::Windows::Forms::CheckBox *chkSelectAll;
			  System::Windows::Forms::TreeView *treeView1;
			  System::Windows::Forms::ColumnHeader *columnHeader2;
			  System::Windows::Forms::TextBox *txtExtents;
			  System::Windows::Forms::Button *btnChoose;
			  System::Windows::Forms::Label *label1;
			  System::Windows::Forms::TextBox *txtDatabase;
			  System::Windows::Forms::Button *btnChangeDiskLocation;
			  System::Windows::Forms::Label *lblStatus;
			  System::Windows::Forms::ColumnHeader *columnHeader3;
			};
		}
	}
}
