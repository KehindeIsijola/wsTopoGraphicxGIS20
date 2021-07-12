#include "AssertionFailedException.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Utilities
			{

				AssertionFailedException::AssertionFailedException() : ApplicationException()
				{
				}

				AssertionFailedException::AssertionFailedException(String ^message) : ApplicationException(message)
				{
				}
			}
		}
	}
}
