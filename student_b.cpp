#include "shared_types.h"

std::unique_ptr<Result> calculateB(std::shared_ptr<const InputData>)
{
    return std::make_unique<Result>(Result{0.0, 0, 0.0});
}
