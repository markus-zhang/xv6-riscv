import pexpect
import re
import argparse


child = pexpect.spawn('make qemu FS=fs')
pattern = re.compile(r"\$")
child.expect(pattern=pattern)
child.sendline('ls')
child.expect(pattern=pattern)
# child.interact()
# child.sendcontrol('A')
# child.send('c') 
lsreturn = (child.before).decode("utf-8")
print(lsreturn)
print("README3        2 30 2441" in lsreturn)
# print(child.after)
child.close()

class QEMU(object):

  def __init__(self, fs='fs', reset=False):
    """
      fs can be 'fs' or 'vfs';
      if reset is true, 
    """
    self.init_command = 'make qemu FS=fs'
    self.fs = fs

    if reset:
      self.build_xv6()
      self.reset_fs()

  
  def reset_fs(self):
    try:
      child = pexpect.spawn(f'rm -f {self.fs}.img')
      console_pattern = re.compile(r"\$")
      child.expect(pattern=console_pattern)

    except pexpect.ExceptionPexpect as e:
      print(f"reset_fs: failed with exception {e}")

  
  def build_xv6(self):
    try:
      child = pexpect.spawn(f'make qemu FS={self.fs}')
      console_pattern = re.compile(r"\$")
      child.expect(pattern=console_pattern)

    except pexpect.ExceptionPexpect as e:
      print(f"build_xv6: failed with exception {e}")

  

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('testname')
    args = parser.parse_args()


if __name__ == 'main':
  main()
