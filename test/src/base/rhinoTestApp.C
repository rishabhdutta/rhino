//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html
#include "rhinoTestApp.h"
#include "rhinoApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "MooseSyntax.h"

InputParameters
rhinoTestApp::validParams()
{
  InputParameters params = rhinoApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

rhinoTestApp::rhinoTestApp(const InputParameters & parameters) : MooseApp(parameters)
{
  rhinoTestApp::registerAll(
      _factory, _action_factory, _syntax, getParam<bool>("allow_test_objects"));
}

rhinoTestApp::~rhinoTestApp() {}

void
rhinoTestApp::registerAll(Factory & f, ActionFactory & af, Syntax & s, bool use_test_objs)
{
  rhinoApp::registerAll(f, af, s);
  if (use_test_objs)
  {
    Registry::registerObjectsTo(f, {"rhinoTestApp"});
    Registry::registerActionsTo(af, {"rhinoTestApp"});
  }
}

void
rhinoTestApp::registerApps()
{
  registerApp(rhinoApp);
  registerApp(rhinoTestApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
// External entry point for dynamic application loading
extern "C" void
rhinoTestApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  rhinoTestApp::registerAll(f, af, s);
}
extern "C" void
rhinoTestApp__registerApps()
{
  rhinoTestApp::registerApps();
}
