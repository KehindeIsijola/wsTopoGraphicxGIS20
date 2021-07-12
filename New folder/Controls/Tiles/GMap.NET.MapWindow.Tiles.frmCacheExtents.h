#pragma once

#include <string>
#include <vector>


namespace GMap
{
	namespace NET
	{
		namespace MapWindow
		{
			namespace Tiles
			{
				class frmCacheExtents : public System::Windows::Forms::Form
				{
				public:
					virtual ~frmCacheExtents()
					{
						this->Dispose(true);

						delete components;
						delete listView1;
						delete columnHeader5;
						delete columnHeader6;
						delete button3;
						delete button4;
						delete button5;
						delete button1;
						delete label4;
						delete label3;
						delete numericUpDown2;
						delete numericUpDown1;
						delete label1;
						delete label2;
					}

					frmCacheExtents();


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

					System::Windows::Forms::ListView *listView1;
					System::Windows::Forms::ColumnHeader *columnHeader5;
					System::Windows::Forms::ColumnHeader *columnHeader6;
					System::Windows::Forms::Button *button3;
					System::Windows::Forms::Button *button4;
					System::Windows::Forms::Button *button5;
					System::Windows::Forms::Button *button1;
					System::Windows::Forms::Label *label4;
					System::Windows::Forms::Label *label3;
					System::Windows::Forms::NumericUpDown *numericUpDown2;
					System::Windows::Forms::NumericUpDown *numericUpDown1;
					System::Windows::Forms::Label *label1;
					System::Windows::Forms::Label *label2;
				};
			}
		}
	}
}
