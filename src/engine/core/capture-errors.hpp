#pragma once

#include <string>

namespace relay {
/**
 * Errors that retrying cannot fix: missing screen-recording permission or entitlements, and a capture the user
 * stopped. Everything else is treated as recoverable.
 */
inline bool terminalCaptureError(const std::string& error) {
  if (error.empty()) return false;
  if (error.find("permission") != std::string::npos || error.find("Permission") != std::string::npos) return true;
  // ScreenCaptureKit's SCError codes for a declined or unauthorised start and a user-stopped stream.
  for (const char* code : {"(-3801)", "(-3803)", "(-3817)"})
    if (error.find(code) != std::string::npos) return true;
  return false;
}
}  // namespace relay
