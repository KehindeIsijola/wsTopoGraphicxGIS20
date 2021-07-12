#include "ArrayListVisitor.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{

				ArrayListVisitor::ArrayListVisitor()
				{
				}

				void ArrayListVisitor::VisitItem(Object ^item)
				{
					items->Add(item);
				}

				ArrayList ^ArrayListVisitor::Items::get()
				{
					return items;
				}
			}
		}
	}
}
