#pragma once

#include "Animation/Action.h"

class CActionList 
{
	BASE_CLASS(CActionList)
public:
  CActionList();
  virtual ~CActionList() {};

	void Configure();

private:
#define ACTION_LIST_VARIABLES(CALL_) \
CALL_(std::string, sFilePath)

#define ACTION_LIST_VECTORS(CALL_) \
CALL_(CAction, tActions)
public:
	ACTION_LIST_VARIABLES(DECLARE_VAR)
	ACTION_LIST_VECTORS(DECLARE_VECTOR)
};