#pragma once

namespace MapWindow
{
	namespace Controls
	{
		/// <summary>
		/// Shows list of options to choose from
		/// </summary>
		class OptionsChooser : public Form
		{
		public:
			virtual ~OptionsChooser()
			{
				this->Dispose(true);

				delete components;
				delete lblMessage;
				delete listBox1;
				delete btnOk;
				delete btnCancel;
			}

			OptionsChooser();

			/// <summary>
			/// Closes the form
			/// </summary>
		private:
			void listBox1_DoubleClick(std::any sender, EventArgs *e);

		public:
			ListBox *getListBox() const;

			Label *getLabel() const;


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

			System::Windows::Forms::Label *lblMessage;
			System::Windows::Forms::ListBox *listBox1;
		public:
			System::Windows::Forms::Button *btnOk;
			System::Windows::Forms::Button *btnCancel;
		};
	}
}
