#pragma once

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{
			class TilesSettingsControl
			{
				/// <summary> 
				/// Required designer variable.
				/// </summary>
			private:
				System::ComponentModel::IContainer *components = nullptr;

				/// <summary> 
				/// Clean up any resources being used.
				/// </summary>
				/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			public:
				virtual ~TilesSettingsControl()
				{
					this->Dispose(true);

					delete components;
					delete chkAddDiskCache;
					delete chkAddRamCache;
					delete label3;
					delete panel3;
					delete chkUseDiskCache;
					delete chkUseRamCache;
					delete label2;
					delete panel2;
					delete chkUseServer;
					delete chkDisplayTiles;
				}

			private:
				void Dispose(bool disposing);

		//		#region Component Designer generated code

				/// <summary> 
				/// Required method for Designer support - do not modify 
				/// the contents of this method with the code editor.
				/// </summary>
				void InitializeComponent();

		//		#endregion

				System::Windows::Forms::CheckBox *chkAddDiskCache;
				System::Windows::Forms::CheckBox *chkAddRamCache;
				System::Windows::Forms::Label *label3;
				System::Windows::Forms::Panel *panel3;
				System::Windows::Forms::CheckBox *chkUseDiskCache;
				System::Windows::Forms::CheckBox *chkUseRamCache;
				System::Windows::Forms::Label *label2;
				System::Windows::Forms::Panel *panel2;
				System::Windows::Forms::CheckBox *chkUseServer;
				System::Windows::Forms::CheckBox *chkDisplayTiles;
			};
		}
	}
}
