#pragma once

#include <string>
#include <vector>
#include "exceptionhelper.h"
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace Tiles { class PrefetcherForm; } } }

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{
		//	#region Usings
		//	#endregion


			class CachingProgressForm : public Form, public MapWinGIS::ICallback, public MapWinGIS::IStopExecution
			{
				#if defined(OCX_VERSION49)
			private:
				PrefetcherForm *parent = nullptr;
				int count = 0;

				/// <summary>
				/// Creates a new instance of the progress form
				/// </summary>
			public:
				virtual ~CachingProgressForm()
				{
					this->Dispose(true);

					delete parent;
					delete components;
					delete progressBar1;
					delete btnCancel;
					delete lblStatus;
					delete button1;
				}

				CachingProgressForm(PrefetcherForm *parent);

			private:
				void CachingProgressForm_Shown(std::any sender, EventArgs *e);

				/// <summary>
				/// Runs caching for a single zoom level
				/// </summary>
				/// <param name="row">The row in the listview to process</param>
				void DoCaching();
		#endif
		//		#region ICallback interface
				/// <summary>
				/// Processes errors which took place in Tiles class
				/// </summary>
			public:
				void Error(const std::wstring &KeyOfSender, const std::wstring &ErrorMsg);

				/// <summary>
				/// Displays progress information
				/// </summary>
				void Progress(const std::wstring &KeyOfSender, int Percent, const std::wstring &Message);

				using ProgressDelegate = std::function<void (int Percent)>;
				/// <summary>
				/// Updates progress bar
				/// </summary>
				/// <param name="Percent"></param>
			private:
				void ShowStatus(int Percent);

		//		#endregion

		//		#region Stop execution
				bool stopped = false;
				void btnCancel_Click(std::any sender, EventArgs *e);

			public:
				bool StopFunction();
		//		#endregion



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

				System::Windows::Forms::ProgressBar *progressBar1;
				System::Windows::Forms::Button *btnCancel;
				System::Windows::Forms::Label *lblStatus;
				System::Windows::Forms::Button *button1;
			};
		}
	}
}
