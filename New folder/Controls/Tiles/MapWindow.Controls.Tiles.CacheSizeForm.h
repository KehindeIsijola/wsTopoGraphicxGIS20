#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace Tiles { class CacheSizeControl; } } }

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{
		//	#region Usings
		//	#endregion

			class CacheSizeForm : public Form
			{
				/// <summary>
				/// Creates a new instance of the CacheSizeForm
				/// </summary>
			public:
				virtual ~CacheSizeForm()
				{
					this->Dispose(true);

					delete components;
					delete button1;
					delete cacheSizeControl1;
				}

				CacheSizeForm(MapWinGIS::Tiles *tiles);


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

				System::Windows::Forms::Button *button1;
				MapWindow::Controls::Tiles::CacheSizeControl *cacheSizeControl1;
			};
		}
	}
}
