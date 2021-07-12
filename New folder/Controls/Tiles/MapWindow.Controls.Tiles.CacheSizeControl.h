#pragma once

#include <string>
#include <vector>
#include "exceptionhelper.h"
#include "stringhelper.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{
		//	#region Usings
		//	#endregion


			class CacheSizeControl : public UserControl
			{
				#if defined(OCX_VERSION49)
			private:
				tkCacheType *cacheType;
				Tiles *tiles;

				/// <summary>
				/// Creates a new instance of the tile control class
				/// </summary>
			public:
				virtual ~CacheSizeControl()
				{
					this->Dispose(true);

					delete cacheType;
					delete tiles;
					delete components;
					delete groupBox2;
					delete lblSize;
					delete progressBar1;
					delete btnClear;
					delete comboBox1;
					delete label1;
					delete panel1;
					delete lblName;
					delete chkAdd;
					delete chkUse;
				}

				CacheSizeControl();

				/// <summary>
				/// Initializes the control
				/// </summary>
				/// <param name="tiles">The reference to map tiles</param>
				/// <param name="cacheType">The type of cache to deal with</param>
				void Init(Tiles *tiles, tkCacheType *cacheType);

				/// <summary>
				/// Updates the state of the form
				/// </summary>
				void UpdateState();
				#endif

				/// <summary>
				/// Displays cache usage form
				/// </summary>
			private:
				void btnClear_Click(std::any sender, EventArgs *e);

				void comboBox1_SelectedIndexChanged(std::any sender, EventArgs *e);

				void chkUse_CheckedChanged(std::any sender, EventArgs *e);

				void chkAdd_CheckedChanged(std::any sender, EventArgs *e);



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

				System::Windows::Forms::GroupBox *groupBox2;
				System::Windows::Forms::Label *lblSize;
				System::Windows::Forms::ProgressBar *progressBar1;
				System::Windows::Forms::Button *btnClear;
				System::Windows::Forms::ComboBox *comboBox1;
				System::Windows::Forms::Label *label1;
				System::Windows::Forms::Panel *panel1;
				System::Windows::Forms::Label *lblName;
				System::Windows::Forms::CheckBox *chkAdd;
				System::Windows::Forms::CheckBox *chkUse;

			};
		}
	}
}
