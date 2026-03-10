#include "rhinoApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "ModulesApp.h"
#include "MooseSyntax.h"

InputParameters
rhinoApp::validParams()
{
  InputParameters params = MooseApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

rhinoApp::rhinoApp(const InputParameters & parameters) : MooseApp(parameters)
{
  rhinoApp::registerAll(_factory, _action_factory, _syntax);
}

rhinoApp::~rhinoApp() {}

void
rhinoApp::registerAll(Factory & f, ActionFactory & af, Syntax & syntax)
{
  ModulesApp::registerAllObjects<rhinoApp>(f, af, syntax);
  Registry::registerObjectsTo(f, {"rhinoApp"});
  Registry::registerActionsTo(af, {"rhinoApp"});

  /* register custom execute flags, action syntax, etc. here */
}

void
rhinoApp::registerApps()
{
  registerApp(rhinoApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
extern "C" void
rhinoApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  rhinoApp::registerAll(f, af, s);
}
extern "C" void
rhinoApp__registerApps()
{
  rhinoApp::registerApps();
}
