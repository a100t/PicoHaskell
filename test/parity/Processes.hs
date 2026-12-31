module Processes where

import System.Environment
import System.Exit
import System.Process
import System.IO
import System.IO.Error (catchIOError)

main = do
  args <- getArgs
  case args of
    ["quiet"] -> exitWith (ExitFailure 7)
    "vector":xs -> do
      print xs
      lookupEnv "UHS_CHILD_TEST" >>= print
    "child":xs -> do
      print xs
      value <- lookupEnv "UHS_CHILD_TEST"
      hPutStrLn stderr (maybe "absent" id value)
      line <- getLine
      putStrLn (reverse line)
    _ -> parent

-- Read back the final arguments after growing the environment. Empty
-- strings must survive even at the boundary between the two vectors.
probe exe fields vars = do
  (_,Just out,_,child) <- createProcess (proc exe ("vector":fields))
    {env = Just vars, std_out = CreatePipe}
  hGetContents out >>= putStr
  waitForProcess child >>= print

parent = do
  exe <- getExecutablePath
  let args = ["child", "", "two words", "a&b", "trailing\\", "embedded\"quote", "\\\"", "100%"]
  (Just input,Just out,Just err,p) <- createProcess (proc exe args)
    { env = Just [("UHS_CHILD_TEST","from=parent")], std_in = CreatePipe, std_out = CreatePipe, std_err = CreatePipe }
  hPutStrLn input "abc"
  hClose input
  status <- waitForProcess p
  again <- waitForProcess p
  print (status == again)
  print status
  hGetContents out >>= putStr
  hGetContents err >>= putStr
  rawSystem exe ["quiet"] >>= print
  probe exe (replicate 12 "") []
  probe exe (map show [1..20::Int] ++ ["", "x y", "\\", ""])
    [("FIRST", replicate 512 'z'), ("UHS_CHILD_TEST", "last=value")]
  catchIOError (rawSystem "missing-uhs-test-command-778AD7" [] >> putStrLn "unexpected success")
    (\_ -> putStrLn "spawn failed")
