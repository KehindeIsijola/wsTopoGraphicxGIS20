#include "Global.h"

namespace MapWindow
{
	namespace Controls
	{

		void Globals::AutoResizeColumns(ListView *listView1)
		{
			for (auto cmn : listView1->Columns)
			{
				int cmnIndex = cmn->Index;
				int maxLength = 0;
				for (int i = 0; i < listView1->Items->Count; i++)
				{
					int length = listView1->Items[i]->SubItems[cmnIndex]->Text->Length;
					if (length > maxLength)
					{
						maxLength = length;
					}
				}

				ColumnHeaderAutoResizeStyle style = maxLength > cmn->Text->Length ? ColumnHeaderAutoResizeStyle::ColumnContent : ColumnHeaderAutoResizeStyle::HeaderSize;
				cmn->AutoResize(style);
			}
		}

		void Globals::MessageBoxExlamation(const std::wstring &message, const std::wstring &caption)
		{
			 MessageBox::Show(message, caption, MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
		}

		void Globals::MessageBoxInformation(const std::wstring &message, const std::wstring &caption)
		{
			MessageBox::Show(message, caption, MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
	}
}
