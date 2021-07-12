#pragma once

#include "exceptionhelper.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{
		//	#region usings
		//	#endregion

			class ChooseExtents : public Form
			{
				/// <summary>
				/// Creates a new instance of ChooseExtents form
				/// </summary>
			public:
				virtual ~ChooseExtents()
				{
					this->Dispose(true);

					delete components;
					delete txtMinLat;
					delete txtMaxLat;
					delete label1;
					delete label2;
					delete txtMaxLng;
					delete txtMinLng;
					delete label3;
					delete label4;
					delete label5;
					delete label6;
					delete btnOk;
					delete groupBox1;
					delete btnCancel;
				}

				ChooseExtents(Extents *ext);

				/// <summary>
				/// Validates the extents
				/// </summary>
			private:
				void btnOk_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Checks the input by user
				/// </summary>
				/// <returns></returns>
				bool CheckData();

				/// <summary>
				/// Retrieves extents
				/// </summary>
				/// <returns></returns>
			public:
				Extents *GetExtents();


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

				System::Windows::Forms::TextBox *txtMinLat;
				System::Windows::Forms::TextBox *txtMaxLat;
				System::Windows::Forms::Label *label1;
				System::Windows::Forms::Label *label2;
				System::Windows::Forms::TextBox *txtMaxLng;
				System::Windows::Forms::TextBox *txtMinLng;
				System::Windows::Forms::Label *label3;
				System::Windows::Forms::Label *label4;
				System::Windows::Forms::Label *label5;
				System::Windows::Forms::Label *label6;
				System::Windows::Forms::Button *btnOk;
				System::Windows::Forms::GroupBox *groupBox1;
				System::Windows::Forms::Button *btnCancel;
			};
		}
	}
}
