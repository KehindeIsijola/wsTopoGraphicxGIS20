#pragma once

#include <string>
#include <stdexcept>

namespace MapWindow
{
	namespace Controls
	{

		/// <summary>
		/// Shows list of options to choose from
		/// </summary>

		/// <summary>
		/// A class to hold static methods
		/// </summary>
		class Dialogs
		{
			/// <summary>
			/// Shows list of options and allows user to choose one of them by double-click or ok button.
			/// </summary>
			/// <param name="list">The list of options as strings</param>
			/// <param name="selectedIndex">The initial selection</param>
			/// <returns>Seleted index or -1 if cancel was pressed</returns>
		public:
			static int ChooseOptions(ArrayList *list, int selectedIndex, const std::wstring &message, const std::wstring &caption);

			/// <summary>
			/// Shows list of options for projection mismatch situations
			/// </summary>
			/// <param name="dontShow">User has marked 'don't show checkbox', so no need to show this dialog</param>
			//public static int ChooseProjectionOptions(ArrayList list, int selectedIndex, string message, string caption, out bool dontShow)
			//{
			//    if (list.Count == 0)
			//        throw new Exception("List of options must not be empty");

			//    OptionsChooser form = new OptionsChooser();
			//    form.chkUseAnswerLater.Visible = true;
			//    form.chkUseAnswerLater.Text = "Don't show this dialog";
			//    form.Text = caption;
			//    form.Label.Text = message;
			//    form.btnCancel.Visible = false;
			//    form.btnOk.Left = form.btnCancel.Left;

			//    form.ListBox.DataSource = list;
			//    if (selectedIndex > 0 && selectedIndex < form.ListBox.Items.Count)
			//        form.ListBox.SelectedIndex = selectedIndex;
			//    else if (form.ListBox.Items.Count > 0)
			//        form.ListBox.SelectedIndex = 0;

			//    int index = (form.ShowDialog() == DialogResult.OK) ? form.ListBox.SelectedIndex : -1;
			//    dontShow = form.chkUseAnswerLater.Checked;

			//    form.Dispose();
			//    return index;
			//}
		};
	}
}
