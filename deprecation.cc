#include "deprecation.h"

#include "absl/status/status.h"
#include "googlesql/common/errors.h"
#include "googlesql/public/error_helpers.h"

namespace googlesql_wasm {

absl::StatusOr<std::vector<googlesql::FreestandingDeprecationWarning>>
GetDeprecationWarnings(const googlesql::AnalyzerOutput& output,
                       const std::string& sql) {
  for (const absl::Status& warning : output.deprecation_warnings()) {
    if (!googlesql::HasErrorLocation(warning)) {
      return absl::FailedPreconditionError(
          "deprecation warnings have no ErrorLocation payload; analyze with "
          "AnalyzerOptions error_message_mode set to "
          "ERROR_MESSAGE_WITH_PAYLOAD");
    }
  }
  return googlesql::StatusesToDeprecationWarnings(output.deprecation_warnings(),
                                                  sql);
}

absl::StatusOr<std::vector<googlesql::FreestandingDeprecationWarning>>
GetParserDeprecationWarnings(const googlesql::ParserOutput& output,
                             const std::string& sql) {
  googlesql::ErrorMessageOptions options;
  options.mode = googlesql::ERROR_MESSAGE_WITH_PAYLOAD;
  return googlesql::StatusesToDeprecationWarnings(
      googlesql::ConvertInternalErrorLocationsAndAdjustErrorStrings(
          options, sql, output.warnings()),
      sql);
}

}  // namespace googlesql_wasm
