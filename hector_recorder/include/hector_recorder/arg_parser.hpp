#ifndef HECTOR_RECORDER_ARG_PARSER_HPP
#define HECTOR_RECORDER_ARG_PARSER_HPP

#include "CLI11.hpp"
#include "rosbag2_storage/storage_options.hpp"
#include "rosbag2_transport/record_options.hpp"
#include <string>

#include <hector_recorder/utils.h>

namespace hector_recorder
{

class ArgParser
{

public:
  ArgParser() = default;
  ~ArgParser() = default;

  void parseCommandLineArguments( int argc, char **argv, CustomOptions &custom_options,
                                  rosbag2_storage::StorageOptions &storage_options,
                                  rosbag2_transport::RecordOptions &record_options );

  /// True if -o/--output was given explicitly on the command line.
  bool outputGiven() const { return output_given_; }

  /// Re-apply an explicit -o/--output after the config was parsed, so it wins over the
  /// config's 'output'. Does nothing if -o was not given.
  void applyOutputOverride( rosbag2_storage::StorageOptions &storage_options ) const;

private:
  CLI::App parser;
  bool output_given_ = false;
  std::string output_;
};

} // namespace hector_recorder

#endif // HECTOR_RECORDER_ARG_PARSER_HPP
