from setuptools import find_packages
from setuptools import setup

setup(
    name='tr_dt35_pointlio',
    version='0.0.0',
    packages=find_packages(
        include=('tr_dt35_pointlio', 'tr_dt35_pointlio.*')),
)
