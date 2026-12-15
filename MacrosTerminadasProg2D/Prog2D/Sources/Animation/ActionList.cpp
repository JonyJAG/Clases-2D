#include "ActionList.h"


BASE_CLASS_IMPLEMENT(CActionList, ACTION_LIST_VARIABLES, ACTION_LIST_VECTORS)

///  ---------------------------------

CActionList::CActionList()
{

}

///  ---------------------------------

void CActionList::Configure()
{
	if (!m_sFilePath.empty())
	{
		pugi::xml_document oDoc;
		pugi::xml_parse_result oResult = oDoc.load_file(m_sFilePath.c_str());
		if (oResult)
		{
			pugi::xml_node oRootNode = oDoc.root();
			Deserialize(oRootNode);
		}
	}

	for (CAction* pAction : m_tActions)
	{
		pAction->Configure();
	}
}
