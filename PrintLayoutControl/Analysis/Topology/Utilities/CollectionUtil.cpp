#include "CollectionUtil.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Text;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Utilities
			{

				IList ^CollectionUtil::Transform(ICollection ^coll, FunctionDelegate<Object^> ^func)
				{
					IList ^result = gcnew ArrayList();
					IEnumerator ^i = coll->GetEnumerator();
					for each (Object ^obj in coll)
					{
						result->Add(func(obj));
					}
					return result;
				}

				void CollectionUtil::Apply(ICollection ^coll, FunctionDelegate<Object^> ^func)
				{
					for each (Object ^obj in coll)
					{
						func(obj);
					}
				}

				IList ^CollectionUtil::Select(ICollection ^coll, FunctionDelegate<Object^> ^func)
				{
					IList ^result = gcnew ArrayList();
					for each (Object ^obj in coll)
					{
						if (true.Equals(func(obj)))
						{
							result->Add(obj);
						}
					}
					return result;
				}
			}
		}
	}
}
