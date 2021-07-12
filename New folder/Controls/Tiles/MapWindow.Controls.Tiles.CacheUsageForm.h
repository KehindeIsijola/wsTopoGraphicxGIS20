#pragma once

#include <string>
#include <vector>
#include "stringhelper.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{
		//	#region Usings
		//	#endregion

			class CacheUsageForm : public Form
			{
		#if defined(OCX_VERSION49)
		//		#region Declarations
			private:
				static constexpr int CMN_NAME = 0;
				static constexpr int CMN_STATUS = 1;
				static constexpr int CMN_CLEAR = 2;
				static constexpr int CMN_SCALES = 3;
				Tiles *tiles = nullptr;
				tkCacheType *cacheType;
		//		#endregion

				/// <summary>
				/// Creates a new instance of the CacheUsageForm
				/// </summary>
			public:
				virtual ~CacheUsageForm()
				{
					this->Dispose(true);

					delete tiles;
					delete cacheType;
					delete components;
					delete dgv;
					delete Column1;
					delete Status;
					delete Column2;
					delete Column3;
					delete btnClearAll;
					delete button1;
				}

				CacheUsageForm(Tiles *tiles, tkCacheType *cacheType);

				/// <summary>
				/// Fills the grid
				/// </summary>
			private:
				void FillGrid();

				/// <summary>
				/// Draws the status bar for every provider
				/// </summary>
				void dgv_CellPainting(std::any sender, DataGridViewCellPaintingEventArgs *e);

				/// <summary>
				/// Handles the click over the cell
				/// </summary>
				void dgv_CellClick(std::any sender, DataGridViewCellEventArgs *e);

				void btnClearAll_Click(std::any sender, EventArgs *e);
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

				System::Windows::Forms::DataGridView *dgv;
				System::Windows::Forms::DataGridViewTextBoxColumn *Column1;
				System::Windows::Forms::DataGridViewTextBoxColumn *Status;
				System::Windows::Forms::DataGridViewButtonColumn *Column2;
				System::Windows::Forms::DataGridViewButtonColumn *Column3;
				System::Windows::Forms::Button *btnClearAll;
				System::Windows::Forms::Button *button1;
			};
		}
	}
}
