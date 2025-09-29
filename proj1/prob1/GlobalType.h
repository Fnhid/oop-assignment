#pragma once

#ifndef GLOBAL_TYPE_H
#define GLOBAL_TYPE_H

enum class ManagerOptions {
  PlanManager,
  RecipeDatabaseManager
};

enum class RecipeOptions {
  Name,
  Description,
  Recipe,
  Image
};


// Manager have duty to maintain what it manages
// When manager edit something, It should know if editing have done correctly,
// So I defined ReturnCode so that manager class know edit status

enum class ReturnCode : int {
  Success,
  Error
};

#endif // GLOBAL_TYPE_H