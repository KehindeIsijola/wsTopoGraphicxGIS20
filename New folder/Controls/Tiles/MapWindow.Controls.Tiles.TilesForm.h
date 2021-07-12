#pragma once

#include <string>
#include <vector>
#include "exceptionhelper.h"
#include "stringhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class IMapWin; } }
namespace MapWindow { namespace Controls { namespace Tiles { class CacheSizeControl; } } }
namespace MapWindow { namespace Controls { namespace Tiles { class FixedTabControl; } } }

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{
		//	#region Usings
		//	#endregion

			class TilesForm : public Form
			{
		#if defined(OCX_VERSION49)
			private:
				Tiles *tiles;
				MapWindow::Interfaces::IMapWin *mapWin;
				std::wstring state = std::wstring::Empty;
				static int tabIndex;

				/// <summary>
				/// Creates a new instance of the ChooseProviderForm
				/// </summary>
			public:
				virtual ~TilesForm()
				{
					this->Dispose(true);

					delete tiles;
					delete mapWin;
					delete components;
					delete treeView1;
					delete button1;
					delete cacheSizeControl1;
					delete cacheSizeControl2;
					delete label2;
					delete txtDiskCachePath;
					delete btnChangeDiskLocation;
					delete panel2;
					delete chkServer;
					delete btnRunCaching;
					delete btnTestConnection;
					delete chkVisible;
					delete tabControl1;
					delete tabPage1;
					delete tabPage2;
				}

				TilesForm(MapWindow::Interfaces::IMapWin *mapWin, Tiles *tiles);

				/// <summary>
				/// Fills the tree with providers. 
				/// </summary>
				/// <remarks>Currently unused. See TilesSettings class.</remarks>
			private:
				void FillTree();

				/// <summary>
				/// Selecting another provider
				/// </summary>
				void treeView1_NodeMouseDoubleClick(std::any sender, TreeNodeMouseClickEventArgs *e);

				/// <summary>
				/// Sets the new location of the disk cache
				/// </summary>
				void btnChangeDiskLocation_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Saves state of the tree and updates the state of the project
				/// </summary>
				void TilesForm_FormClosing(std::any sender, FormClosingEventArgs *e);

				void chkServer_CheckedChanged(std::any sender, EventArgs *e);

				/// <summary>
				/// Runs caching
				/// </summary>
				void btnRunCaching_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Changes the visibility of tiles
				/// </summary>
				void chkVisible_CheckedChanged(std::any sender, EventArgs *e);

				/// <summary>
				/// Checks internet connection via MapWinGIS
				/// </summary>
				void btnTestConnection_Click(std::any sender, EventArgs *e);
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

		//		#region Windows Form Designer generated code

				/// <summary>
				/// Required method for Designer support - do not modify
				/// the contents of this method with the code editor.
				/// </summary>
				void InitializeComponent();

		//		#endregion

				System::Windows::Forms::TreeView *treeView1;
				System::Windows::Forms::Button *button1;
				CacheSizeControl *cacheSizeControl1;
				CacheSizeControl *cacheSizeControl2;
				System::Windows::Forms::Label *label2;
				System::Windows::Forms::TextBox *txtDiskCachePath;
				System::Windows::Forms::Button *btnChangeDiskLocation;
				System::Windows::Forms::Panel *panel2;
				System::Windows::Forms::CheckBox *chkServer;
				System::Windows::Forms::Button *btnRunCaching;
				System::Windows::Forms::Button *btnTestConnection;
				System::Windows::Forms::CheckBox *chkVisible;
				FixedTabControl *tabControl1;
				System::Windows::Forms::TabPage *tabPage1;
				System::Windows::Forms::TabPage *tabPage2;
			};
		}
	}
}
