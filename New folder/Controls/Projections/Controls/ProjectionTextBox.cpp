#include "ProjectionTextBox.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			ProjectionTextBox::ProjectionTextBox()
			{
				//Font font = new Font("Courier New", 10.0f);
				Font *font = new Font(this->getFont()->Name, 10.0f);
				this->setFont(font);
			}

			void ProjectionTextBox::ShowProjection(const std::wstring &projection)
			{
				if (StringHelper::trim(projection)->Length == 0)
				{
					return;
				}

				std::wstring s = this->FormatWkt(projection);

				this->setText(s);
				this->SelectAll();
				this->setSelectionColor(Color::Black);
				this->setSelectionLength(0);
				this->FormatProjection();
			}

			void ProjectionTextBox::FormatProjection()
			{
				this->FormatProjection(0, this->getText()->Length - 1);
			}

			void ProjectionTextBox::FormatProjection(int start, int end)
			{
				// marking parameters
				int position = start;
				std::wstring s = this->getText();
				do
				{
					int i = position;
					while (i < s.length() - 1 && s[i] != L'[')
					{
						i++;
					}

					if (s[i] == L'[')
					{
						this->Select(position, i - position);
						this->setSelectionColor(Color::DarkGreen);
					}

					position = i;
					position = (int)s.find(L"\n", position);

				} while (position != -1);

				// marking text values
				bool started = false;
				position = 0;
				for (int i = position; i < s.length(); i++)
				{
					if (s[i] == L'\"')
					{
						if (!started)
						{
							position = i;
						}
						else
						{
							this->Select(position + 1, i - position - 1);
							this->setSelectionColor(Color::Maroon);
						}
						started = !started;
					}
				}
			}

			ProjectionTextBox::Break::Break(int position, int level)
			{
				Position = position;
				Level = level;
			}

			std::wstring ProjectionTextBox::FormatWkt(const std::wstring &s)
			{
				std::vector<Break> list;

				int level = 0;
				for (int i = 0; i < s.length(); i++)
				{
					if (s[i] == L'[')
					{
						int j = i;
						j--;

						// skipping spaces between name and [ (if any)
						while (j >= 0 && s[j] == L' ')
						{
							j--;
						}

						// skipping name
						while (j >= 0 && (s[j] != L',' && s[j] != L' '))
						{
							j--;
						}

						j++;

						Break br = Break(j, level);
						list.push_back(br);
						level++;
					}

					if (s[i] == L']')
					{
						level--;
					}
				}

				// inserting breaks
				std::wstring output = L"";
				if (list.size() > 0)
				{
					output = s.substr(0, list[1].Position);

					for (int i = 1; i < list.size(); i++)
					{
						int begin = list[i].Position;
						int end = (i == list.size() - 1) ? s.length() - 1 : list[i + 1].Position;

						output += L'\n'; //Environment.NewLine;
						output += std::wstring(L' ', 4 * list[i].Level);
						output += s.substr(begin, end - begin)->Trim();
					}
				}

				return output;
			}
		}
	}
}
