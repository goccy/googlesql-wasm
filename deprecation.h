#ifndef GOOGLESQL_WASM_DEPRECATION_H_
#define GOOGLESQL_WASM_DEPRECATION_H_

#include <string>
#include <vector>

#include "absl/status/statusor.h"
#include "googlesql/parser/parser.h"
#include "googlesql/public/analyzer_output.h"
#include "googlesql/public/deprecation_warning.pb.h"

namespace googlesql_wasm {

// Warnings require ERROR_MESSAGE_WITH_PAYLOAD to preserve source locations.
absl::StatusOr<std::vector<googlesql::FreestandingDeprecationWarning>>
GetDeprecationWarnings(const googlesql::AnalyzerOutput& output,
                       const std::string& sql);

// Parser warnings use byte offsets into the original SQL.
absl::StatusOr<std::vector<googlesql::FreestandingDeprecationWarning>>
GetParserDeprecationWarnings(const googlesql::ParserOutput& output,
                             const std::string& sql);

}  // namespace googlesql_wasm

#endif  // GOOGLESQL_WASM_DEPRECATION_H_
